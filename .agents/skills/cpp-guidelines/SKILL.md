---
name: cpp-guidelines
description: >-
  Personal modern C++20 coding, naming, API design, performance, and testing
  guidelines. Use whenever authoring, refactoring, or reviewing C++ headers,
  source files, or unit tests to enforce naming conventions, C++20 idioms,
  strict noexcept/error contracts, performance patterns, and test quality.
---

# C++20 Engineering Guidelines

Reusable C++ guidelines focused on judgment calls, idioms, and invariants that
automated formatters cannot enforce. Mechanical formatting belongs in
`.clang-format`; mechanical lint & naming checks belong in `.clang-tidy`.
For anything not explicitly covered by this skill or its references, fall back
to the ISO C++ Core Guidelines.

## Standard & Portability Policy

- **Core target: C++20 strictly** (`-std=c++20`, compiler extensions disabled).
- Write portable ISO C++20 that compiles cleanly across GCC, Clang, and MSVC
  under strict warnings (`-Wall -Wextra -Wconversion -Wcast-align -Wpedantic -Werror`
  / `/W4 /WX`).
- **Future standard opt-ins (e.g., C++26 reflection):** Do not leak C++23/C++26
  features into C++20 core headers. Add version-specific guidance in a dedicated
  reference file (e.g., `references/cpp26-reflection.md`) and gate any code
  strictly behind standard feature-test macros (e.g., `#if defined(__cpp_impl_reflection)`)
  or separate opt-in targets.

## Quick Reference (Non-Negotiable Rules)

- **Naming:** STL-like `snake_case` for namespaces, classes/structs, functions,
  variables, and files. Prefix concepts with `c_`. Prefix **`private`** data
  members and **`private`** helper methods with `_snake_case` (never `public` or
  `protected`, never `_Upper` or `__`, and never at global/namespace scope).
  Use explicit `this->` inside member functions.
- **Aliases & Enums:** Public type aliases end in `_type`; internal/tag aliases
  end in `_t` (paired with a non-`_t` `inline constexpr` value for tag types).
  Template parameters use `PascalCase` or terse uppercase (`T`, `ArgT`, `CR`) —
  never `_T`. Use scoped `enum class` with small explicit underlying types
  (`bool`, `std::uint8_t`) and 1-letter discriminator prefixes when using
  `using enum`.
- **Syntax:** Use alternative logical operators (`and`, `or`, `not`) in all C++
  code (standard `&&`, `||`, `!` only in preprocessor `#if`). Use trailing return
  types only if necessary. Always write `inline constexpr` (in that order) for
  header constants. Use `'\n'` instead of `std::endl`.
- **Modern C++20:** Constrain templates with `concept` + `requires` (zero
  `std::enable_if` / SFINAE): use mutually exclusive concept/`requires`
  overloads when specializations have distinct behavior, and `if constexpr`
  when implementations are mostly shared and only parts differ. Avoid
  preprocessor macros at all costs (permitted only at the absolute minimum for
  feature gates such as future C++26 reflection or test-only guards). Prefer
  `std::string_view`, `std::span`, `std::optional`, `std::variant`,
  `std::format`, and `std::ranges`.
- **Safety & Contracts:** Apply `noexcept` strictly — never on functions that
  allocate, format, do I/O, or delegate to throwing calls. Never use exceptions
  for internal control flow. Omit top-level `const` on by-value parameters in
  declarations. Apply `[[nodiscard]]` to pure functions, getters, and factories.
  Zero raw owning `new`/`delete`.

## Deep References

Read only the reference files relevant to the current task:

| Topic | Reference | When to Read |
| :--- | :--- | :--- |
| Naming, file/class layout, namespaces, Doxygen | [naming-and-layout.md](./references/naming-and-layout.md) | Creating new headers/types, naming symbols, writing docs |
| C++20 idioms, ownership, exceptions, `noexcept` | [modern-cpp20-idioms.md](./references/modern-cpp20-idioms.md) | Writing templates/concepts, error paths, resource ownership |
| Parameter passing, allocations, APIs, compile time | [performance-and-api.md](./references/performance-and-api.md) | Designing public APIs, optimizing hot paths or header weight |
| Unit tests, fixtures, assertions, edge cases | [testing.md](./references/testing.md) | Writing or reviewing `doctest` unit tests and test fixtures |

## Authoring & Code-Review Checklist

Before finalizing new C++ code or reviewing a diff, verify:

1. **Naming & Syntax**
   - [ ] `snake_case` types/functions/files, `c_` concepts, `_snake_case` on `private` members/methods only, explicit `this->` in methods.
   - [ ] Zero reserved identifiers (`_Upper`, `__`, global `_leading`).
   - [ ] `and`/`or`/`not` used everywhere outside `#if`; no trailing return types; `inline constexpr` ordering; `'\n'` instead of `std::endl`.
2. **Types, Safety & Contracts**
   - [ ] Concepts match the exact semantic requirements (e.g., `forward_range` vs. `range`); zero SFINAE; constrained overloads used for distinct specializations and `if constexpr` for localized differences.
   - [ ] Zero unnecessary preprocessor macros (only minimal feature gates or test-only guards).
   - [ ] Every `noexcept` function genuinely cannot throw (no hidden allocations, formatting, I/O, or throwing delegates).
   - [ ] No `try`/`catch` used for expected internal branching; domain exceptions follow the project hierarchy.
   - [ ] Single-argument constructors are `explicit` unless implicit conversion is intentional; `[[nodiscard]]` on getters/pure functions/factories (including virtual bases).
   - [ ] No raw owning pointers; any non-owning raw pointer/reference has an explicit lifetime invariant (and copy/move deleted if self-referential).
3. **Performance & Hygiene**
   - [ ] By-value parameters omit top-level `const` in declarations; `std::string_view` and `std::span` passed by value; owned sinks passed by value + `std::move`.
   - [ ] `.reserve()` used where container size is known; no accidental `return std::move(local_var);` breaking NRVO.
   - [ ] No unnecessary heavy transitive includes (`<iostream>`, `<regex>`, `<filesystem>`) in core headers.
4. **Verification & Tests**
   - [ ] Behavior and edge cases covered by behavioral unit tests (`"<subject> should ..."`).
   - [ ] Builds cleanly with strict warnings (`-Werror` / `/WX`), passes formatting, and passes `clang-tidy` on changed files.
