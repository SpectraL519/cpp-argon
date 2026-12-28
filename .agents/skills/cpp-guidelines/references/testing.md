# Unit Testing Conventions (`doctest`)

## File & Suite Structure

- One test file per component or cohesive behavioral area: `test_<component>.cpp`.
- Wrap each test file in a matching test suite:
  ```cpp
  TEST_SUITE_BEGIN("test_<component>");
  // ...
  TEST_SUITE_END(); // test_<component>
  ```
- Place file-local constants and helper utilities inside an anonymous namespace
  (`namespace { ... } // namespace`) at the top of the test file.
- Name the system-under-test alias `sut_type` and instance variable `sut` for
  immediate scannability across suites.

## Naming & Scenario Design

- Write `TEST_CASE` and `TEST_CASE_FIXTURE` names as complete behavioral
  specifications:
  `"<subject/method> should <expected behavior> [when/if <condition>]"`
  - Example: `"parse_args should throw when required positional values are missing"`
- Use `SUBCASE("...")` to share setup cleanly across closely related variations
  instead of duplicating test cases.
- Use `CAPTURE(var)` before assertions inside loops or parameterized subcases so
  failures print the exact offending input.

## Assertion Specificity

Prefer the most informative `doctest` macro available:
- Equality / inequality: `CHECK_EQ`, `CHECK_NE`, `REQUIRE_EQ`, `REQUIRE_NE`
  (use `REQUIRE*` when subsequent assertions would crash or be meaningless on
  failure, e.g., checking vector size before indexing).
- Booleans: `CHECK(expr)` and `CHECK_FALSE(expr)` (avoid `CHECK(not expr)` when
  `CHECK_FALSE(expr)` gives cleaner failure diagnostics).
- Exceptions:
  - `CHECK_NOTHROW(expr)` for valid paths.
  - `CHECK_THROWS_AS(expr, exception_type)` when only the type matters.
  - `CHECK_THROWS_WITH_AS(expr, "exact message", exception_type)` whenever the
    formatted diagnostic message is part of the public contract.

## White-Box Testing & Fixtures

- Keep private implementation details private in production builds.
- When internal state or helper methods (e.g., tokenizers, internal resolvers)
  need direct unit testing, place a shared fixture in a dedicated `*_testing`
  namespace and befriend it strictly under a test-only compile macro:

  ```cpp
  #ifdef MY_LIB_TESTING
      friend struct ::my_lib_testing::parser_test_fixture;
  #endif
  ```

- **Limit test suite / fixture inheritance:** Prefer flat `SUBCASE` blocks by
  default. Subclass a base fixture only when avoiding inheritance would
  otherwise force nested or repeated `SUBCASE` blocks across test cases.

## Edge-Case Coverage Checklist

Every feature or bugfix should test:
- [ ] Happy path(s) and default configuration behavior.
- [ ] Empty inputs, zero-count boundaries, and maximum/minimum bounds.
- [ ] Invalid configurations and malformed inputs (exact exception type + message).
- [ ] State reset / repeated invocation behavior (no stale state leakage).
- [ ] Const-correctness (calling `const` getters on `const` references) and
      special-member traits (`static_assert` where copy/move is intentionally
      deleted or nothrow-movable).
- [ ] Clean compilation of tests under strict compiler warnings (`-Werror` / `/WX`)
      so `-Wconversion`, `-Wuninitialized`, and unused-result (`[[nodiscard]]`)
      regressions are caught immediately.
