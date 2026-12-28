# Naming, Syntax, and Layout Conventions

## Naming Table

| Entity | Convention | Examples | Notes |
| :--- | :--- | :--- | :--- |
| Namespaces | `snake_case` | `my_lib`, `my_lib::detail`, `my_lib::traits` | Use C++17 nested syntax `namespace a::b` if possible |
| Classes / Structs | `snake_case` | `argument_parser`, `text_style`, `token_type` | STL-like style |
| Public Type Aliases | `snake_case` + `_type` | `value_type`, `count_type`, `result_type` | Matches standard container conventions |
| Internal Type Aliases | `snake_case` + `_t` | `node_ptr_t`, `action_t`, `entry_vec_t` | Private or `detail::` aliases |
| Tag Types & Values | `<name>_t` + `inline constexpr <name>` | `dynamic_name_t` / `dynamic_name` | Pair tag struct with `inline constexpr` object |
| Concepts | `c_` + `snake_case` | `c_readable`, `c_range_of`, `c_value_action` | Always prefixed with `c_` |
| Type Traits | `snake_case` (`_v` / `_t`) | `is_instantiation_of`, `is_instantiation_of_v` | Mirrors `<type_traits>` |
| Template Parameters | `PascalCase` or terse uppercase | `T`, `U`, `It`, `ArgT`, `CR`, `ValueRange` | **Never** `_T` or `__` (reserved UB) |
| Public / Protected Methods & Free Functions | `snake_case` | `parse_args`, `has_value`, `reset`, `join` | Predicates: `is_*`, `has_*`, `empty()` |
| Fluent Setters | Noun / adjective `snake_case` | `help(...)`, `required(...)`, `with_prefix(...)` | Return `Self&` (`*this`) |
| Private Helper Methods | `_` + `snake_case` | `_tokenize`, `_resolve_name`, `_parse_impl` | Strictly `private` class scope only |
| Private Data Members | `_` + `snake_case` | `_name`, `_values`, `_flags` | Strictly `private` class scope only |
| Public Aggregate / Struct Members | `snake_case` (no `_`) | `rgb_color::r`, `token::type`, `config::width` | No leading underscore on public data |
| Public / Namespace Constants | `snake_case` | `min_bound`, `default_delimiter` | Declared `inline constexpr` in headers |
| Private Static Constants | `_` + `snake_case` | `_default_required`, `_assign_char` | `static constexpr` inside `private:` |
| Scoped Enums | `enum class` `snake_case` | `enum class match_type : std::uint8_t` | Small explicit underlying type (`bool`, `std::uint8_t`) |
| Enumerators (with `using enum`) | `<1-char>_` + `snake_case` | `m_any`, `m_primary`, `t_value`, `t_flag` | Prevents name collisions when brought into scope |
| Enumerators (qualified only) | `snake_case` | `unknown_policy::fail`, `unknown_policy::warn` | No prefix needed when never `using enum`'d |
| Macros (strictly restricted) | `UPPER_SNAKE_CASE` | `MY_LIB_TESTING` | Avoid at all costs; permitted only at the absolute minimum for feature gates or test-only guards |
| Files | `snake_case.hpp` / `.cpp` | `argument_parser.hpp`, `test_string_util.cpp` | Match primary type or module |

## Reserved Identifier Guardrails

The C++ standard reserves:
- Any identifier containing double underscores (`__`).
- Any identifier starting with `_` followed by an uppercase letter (`_T`, `_Impl`).
- Any identifier starting with `_` in the global namespace.

Therefore, leading-underscore `_snake_case` is permitted **only** for `private`
class members, `private` methods, and `private` static constants (always lowercase
after `_`). Never use `_T` for template parameters or `_helper` for free
functions.

## Member Access & Syntax Rules

- **Explicit `this->`:** Qualify non-static member variable and non-static member
  function accesses with `this->` inside class methods (`this->_values`,
  `this->_parse_impl(...)`, `this->has_value()`). Reference `static` members
  unqualified or via `class_name::_const` rather than `this->`. This makes
  member vs. local scope unmistakable and avoids dependent-base lookup surprises
  in class templates.
- **Alternative Logical Operators:** Always write `and`, `or`, and `not` instead
  of `&&`, `||`, and `!` in C++ code. Keep `&&`, `||`, `!` exclusively inside
  preprocessor directives (`#if`, `#elif`).
- **No Trailing Return Types:** Use traditional prefix return types everywhere.
  (Keep `modernize-use-trailing-return-type` disabled in `.clang-tidy`.)
- **Consistent Constant Qualifiers:** Write `inline constexpr` (never
  `constexpr inline`) for namespace-scope header constants so linkage is
  consistent across translation units.

## Header Structure & Namespaces

Every header follows this top-to-bottom structure:

1. Project license header (if required by the repo).
2. File-level Doxygen header (`/// @file ...`, `/// @brief ...`).
3. `#pragma once` (preferred over `#ifndef` include guards).
4. Includes grouped and sorted (project `"..."` headers first, then external
   `<...>` headers, then `<std>` headers).
5. `namespace lib::sub { ... } // namespace lib::sub` (with matching closing
   comment).

Namespace boundaries:
- Never place `using namespace ...;` at namespace scope in a header.
- Place internal implementation types, tokens, formatters, and helpers in
  `namespace <lib>::detail` (and under a `detail/` subdirectory) so public
  headers expose a clean API surface.
- Prefer hidden `friend` definitions inside classes for symmetric operators
  (`operator==`, `operator<=>`, `operator<<`) to restrict ADL cleanly.

## Class Layout

Order sections consistently inside classes:

```cpp
class example {
public:
    // 1. Public nested enums and type aliases (`*_type`)
    // 2. Constructors, destructor, special member declarations (= default / = delete)
    // 3. Attribute getters & fluent setters
    // 4. State queries & core operations
    // 5. Hidden friend operators & friend declarations
    // 6. Public static constexpr constants

protected:
    // Virtual / subclass extension hooks (no leading underscore)

private:
    // 1. Private aliases (`*_t`) and internal helper structs/enums
    // 2. Private helper methods (`_snake_case`), grouped with `// --- section ---`
    // 3. Data members (`_snake_case`), grouped with `// --- attributes ---`, etc.
    // 4. Private static constexpr constants (`_snake_case`)
};
```

## Doxygen & Comments

- Use triple-slash `///` comments for all public API documentation (`@brief`,
  `@tparam`, `@param`, `@return`, `@throws`, `@note`, `@see`, `@ingroup` when
  the project defines Doxygen groups) and `///<` for trailing member/enumerator
  docs.
- Use `//` for brief implementation comments explaining **why** (invariants,
  non-obvious edge cases), never narrating **what** obvious code does.
- Keep comments synchronized with refactors — stale parameter names, removed
  types, or copy-pasted docblocks are defects.
- Use `// clang-format off` / `// clang-format on` only in rare alignment cases
  and keep the region as narrow as possible.
