# Performance, API Design & Compile-Time Hygiene

## Parameter Passing Matrix

| Parameter Kind | Signature | Rationale |
| :--- | :--- | :--- |
| Small trivial types (`bool`, `int`, `std::size_t`, enums, iterators, tags) | By value (`bool verbose`) | Fits in registers; zero indirection |
| Read-only string | `std::string_view` by value | Avoids heap allocation and extra indirection (never `const std::string_view&`) |
| Read-only contiguous sequence | `std::span<const T>` by value | Zero-copy, container-agnostic |
| Owned sink stored by callee | By value + `std::move` (`std::string name`) | Single overload handles both lvalues (1 copy + move) and rvalues (move only) |
| Large non-trivial read-only object | `const T&` | Avoids copying |
| Generic forwarding parameter | Constrained `T&&` + `std::forward<T>` | Preserves value category cleanly |

- **Omit top-level `const` on by-value parameters in declarations:** Top-level
  `const` on a value parameter (`const bool v`, `const std::string_view s`) is
  ignored by the C++ type system in declarations and adds noise to headers.
  Write `bool v` and `std::string_view s` in declarations.

## Return Values & Small-Value Optimization

- **Trust NRVO / guaranteed copy elision:** Return local objects by value
  directly (`return result;`). Never write `return std::move(result);` on a
  direct local variable — it inhibits NRVO.
  - *Exception:* When returning a **subobject/member** of a local struct
    (`return std::move(state.unknown_args);`), NRVO does not apply, so
    `std::move` is appropriate and avoids a copy.
- **Generic getter return optimization:** When returning a stored value of
  template type `T`, return `T` by value when
  `std::is_trivially_copyable_v<T> and sizeof(T) <= sizeof(void*)`, and
  `const T&` otherwise:

```cpp
template <typename T>
using result_type = std::conditional_t<
    std::is_trivially_copyable_v<T> and sizeof(T) <= sizeof(void*),
    T,
    const T&
>;
```

This avoids copies for large types, avoids indirection for small scalars, and
avoids dangling/proxy-reference issues with specializations like `std::vector<bool>`.

## Allocations & Zero-Overhead Layout

- **Pre-allocate known sizes:** Call `.reserve(...)` on `std::vector` and
  `std::string` whenever the exact size or a tight upper bound is known before a
  loop or range transformation.
- **Conditional zero-size members (`[[no_unique_address]]`):** In class
  templates where certain fields only apply to a subset of specializations,
  pair `std::conditional_t<Condition, RealType, empty_t>` with
  `[[no_unique_address]]` so unused fields consume zero storage.
- **Compact flag layout:** Group boolean configuration/state flags into C++20
  default-initialized bitfields (`bool _hidden : 1 = false;`) at the end of
  member layout to reduce object size and padding.

## Fluent / Builder API Design

- Configuration setters return `Self&` (`return *this;`) to support readable
  chained configuration without intermediate variables.
- Name fluent setters after the property (`help(...)`, `required(...)`,
  `hidden(...)`) and pair with clear getters (`help()`, `is_required()`,
  `is_hidden()`).
- Maintain pointer/reference stability for objects returned by reference from
  builder registration methods (e.g., store in `std::unique_ptr` /
  `std::shared_ptr` rather than returning references into a reallocating
  `std::vector<T>`).
- Apply `[[nodiscard]]` on all getters, pure helpers, and builders that produce
  a value whose discard would be a bug.

## Header-Only & Compile-Time Hygiene

- **Minimize heavy transitive includes:** Every `#include` in a header-only
  library is paid by every consumer translation unit.
  - Prefer `<iosfwd>` or `<ostream>` over `<iostream>` when only stream
    operators or formatting declarations are needed.
  - Avoid pulling `<regex>` or `<filesystem>` into core headers unless required
    by that specific header's API.
- **Deliberate type erasure:** Use `std::function` at configuration/callback
  boundaries where flexibility matters, not inside tight per-element inner loops
  where a constrained template callable avoids heap allocation and indirect calls.
- **Limit template instantiation bloat:** Factor type-independent parsing,
  formatting, or validation logic out of class templates into non-template base
  classes or `detail::` helper functions.
- **Avoid `auto` obscurity in public APIs:** Use `auto` freely for iterators,
  lambdas, structured bindings, and obvious local initializers, but spell out
  concrete return types on public API functions so callers and docs stay clear.
