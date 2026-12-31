# Modern C++20 Idioms, Ownership & Contracts

## Concepts, `requires`, and Compile-Time Dispatch

- **Zero SFINAE:** Use C++20 `concept` definitions and `requires` clauses instead
  of `std::enable_if`, `std::void_t`, or tag-dispatch boilerplate.
- **Exact Constraints:** Make sure every concept enforces the true semantic
  contract — never weaken a concept accidentally (e.g., `c_forward_range_of`
  must require `std::ranges::forward_range<R>`, not just `std::ranges::range<R>`;
  `c_forward_iterator_of` must require `std::forward_iterator<It>`).
- **Consistent Overloads:** When multiple overloads represent the same operation
  (e.g., range, `std::initializer_list`, and variadic pack overloads), verify
  their `requires` constraints are consistent across all overloads.
- **Constrained Overloads vs. `if constexpr`:**
  - When a function has the same parameter list across template specializations
    but **distinct behavior** depending on template parameters, specialize via
    separate template overloads constrained with mutually exclusive concepts /
    `requires` clauses instead of branching with `if constexpr` inside a single
    function body.
  - When the implementations are **mostly the same** and only a small portion
    differs, keep a single function and use `if constexpr` for the diverging
    part to avoid duplicating shared logic.
  - Use trailing `requires` clauses on member functions to conditionally enable
    APIs by template parameter.
- **Abbreviated Function Templates:** Constrained `auto` parameters
  (`const std::convertible_to<value_type> auto&...`) are encouraged when they
  keep signatures clearer than an explicit `template <...>` list.

## Preferred C++20 Vocabulary & Features

| Need | Preferred Solution | Avoid |
| :--- | :--- | :--- |
| Read-only string view | `std::string_view` | `const char*` / `const std::string&` (unless null-termination required) |
| Contiguous sequence view | `std::span<const T>` / `std::span<T>` | Raw `(ptr, size)` pairs |
| Optional value | `std::optional<T>` | Sentinel magic values (`-1`, `""`, `nullptr`) when absence is semantic |
| Closed sum type | `std::variant<...>` + `std::visit` | Untagged `union` or `void*` |
| String formatting | `std::format` | `std::ostringstream` chains for message formatting |
| Algorithms & pipelines | `std::ranges::*`, `std::views::*` | Raw index/iterator loops when a range algorithm is clearer |
| Comparisons | `operator<=>` / defaulted `operator==` | Hand-written boilerplate `<`, `<=`, `>`, `>=`, `!=` |
| Aggregate construction | Designated initializers `{.field = val}` | Ambiguous positional lists on multi-field structs |
| Compact boolean flags | Bitfields with default initializers (`bool _flag : 1 = false;`) | Uninitialized bitfields or manual bitmask boilerplate |
| Scoped enum ergonomics | `using enum` inside functions/classes with 1-letter prefixed enumerators | Unscoped `enum` |
| Line breaks on streams | `'\n'` (explicit `std::flush` only if required) | `std::endl` |
| Type conversions | `static_cast`, `const_cast`, `dynamic_cast`, `std::bit_cast` | C-style casts `(T)x` |

## Value Semantics & Ownership

- **Value semantics by default:** Prefer value types and owning standard
  containers (`std::vector`, `std::string`, lightweight structs) over explicit
  pointer indirection (`std::unique_ptr`, `std::shared_ptr`), unless
  polymorphism, shared lifetime, or pointer/reference stability is actually
  needed.
- **Smart pointers for heap/polymorphic ownership:**
  - `std::unique_ptr<T>` for sole ownership or pointer/reference stability.
  - `std::shared_ptr<T>` **only** when ownership is genuinely shared across
    independent containers or lifetimes.
  - **Zero raw owning `new` / `delete`.** Use `std::make_unique` / `std::make_shared`.
- **Non-owning pointers & references:** Raw pointers (`T*`) or references (`T&`)
  express non-owning observation only. Document lifetime invariants, and
  explicitly `= delete` copy/move constructors and assignment operators on any
  class whose internals hold back-pointers or self-references.

## Error Handling & API Contracts

- **Typed exception hierarchy:** Derive domain exceptions from a single project
  base inheriting `std::runtime_error`, with `explicit` constructors and `static`
  factory methods that standardize message formatting via `std::format`.
- **Consistent taxonomy:** Keep configuration errors, parse/runtime failures,
  lookup errors, and type mismatches mapped cleanly to the project's domain
  exception types so top-level error handlers (`try_*` wrappers) do not let
  unrelated standard exceptions escape unexpectedly.
- **No exception-driven internal control flow:** Exceptions represent contract
  violations or exceptional failures, never normal branching. Internally, check
  state (`has_value()`, `empty()`) or return a pointer / `std::optional` instead
  of throwing and immediately catching `std::logic_error`.

```cpp
// Don't: throw and catch for normal fallback
try {
    return this->value();
}
catch (const std::logic_error&) {
    return fallback;
}

// Do: branch directly on state
if (this->has_value()) {
    return this->value();
}
return fallback;
```

## Strict `noexcept` Discipline

Marking a function `noexcept` is a **binary contract**: if anything inside it
throws, the runtime calls `std::terminate()` immediately without stack unwinding.

- **Mark `noexcept` ONLY when genuinely non-throwing:**
  - Trivial getters returning references, views, counts, or boolean flags.
  - Pure non-allocating `constexpr` arithmetic/comparisons.
  - Move constructors, move assignment operators, and `swap` (when member moves
    are nothrow — critical for `std::vector` reallocation).
  - Container `.clear()` / state resets that perform no allocations or throwing
    callbacks.
- **NEVER mark `noexcept` when the function:**
  - Allocates memory (`std::string`, `std::vector`, `std::make_unique`,
    `std::format`, `std::ostringstream`, `std::function` construction).
  - Performs stream I/O (`std::ostream::operator<<`).
  - Delegates to any function that can throw (e.g., lookups, validation, range
    construction, registration).

```cpp
// Don't: allocates and delegates to throwing code under noexcept
inline bool is_used(std::string_view name) const noexcept {
    return this->_parser->is_used(name); // throws lookup_failure -> std::terminate!
}

// Do: omit noexcept when throwing is possible
inline bool is_used(std::string_view name) const {
    return this->_parser->is_used(name);
}
```

## Constructors, `[[nodiscard]]`, Macros, and Narrowing

- **Avoid preprocessor macros at all costs:** Replace value, function, and
  conditional-logic macros with `inline constexpr`, templates, `concept`, and
  `if constexpr`. Macros are allowed **only** for:
  - Enabling opt-in language/library features (e.g., future C++26 reflection
    for static configuration definitions, feature-test macros).
  - Minimal testing-specific definitions/declarations (e.g., `#ifdef <PROJECT>_TESTING`
    befriending white-box test fixtures).
  Keep both to the absolute minimum.
- Mark single-argument constructors `explicit` unless implicit conversion is an
  intentional ergonomic feature (e.g., wrapper/view types).
- Mark pure functions, getters, predicates, and factory functions `[[nodiscard]]`
  — including virtual interface declarations on base classes, not only overrides.
- Avoid implicit narrowing conversions (`-Wconversion`): use explicit typed
  literals (`0uz` is C++23, so use `std::size_t{0}` or `0ull` in C++20) and
  checked `static_cast` where narrowing is deliberate.
