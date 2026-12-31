# CPP-ARGON — Agent Guidelines

`cpp-argon` is a header-only C++20 command-line argument parsing library (`include/argon/`).

## Repository Layout

- `include/argon/` — Public and internal (`detail/`) C++20 headers
- `tests/` — `doctest` unit tests (`tests/source/test_*.cpp`, fixtures in `tests/include/`, entry point `tests/app/main.cpp`)
- `examples/` — Example CLI applications (built by both CMake and Bazel in CI)
- `docs/` — MkDocs Material site (`docs/pages/argon/`), Doxygen groups (`docs/config/groups.dox`), and concept doc generator (`docs/scripts/gen_concept_docs.py`)
- `scripts/` — Repo automation (`format.py`, `check_license.py`, `check_version.py`); always run Python scripts via `uv run`

## C++ Core Conventions

Follow the `cpp-guidelines` skill for full C++20 authoring and code-review standards. Project-specific `cpp-argon` rules:

- **Standard & layout:** Header-only C++20 strictly for core `include/argon/` headers (future C++26 reflection extensions must be opt-in and feature-test-macro guarded). Keep internal implementation details under `include/argon/detail/` (`namespace argon::detail`).
- **Style & contracts:** STL-like `snake_case`, `c_` concepts, `_snake_case` strictly for `private` fields/methods + explicit `this->`, `and`/`or`/`not` tokens, trailing return types only when necessary, strict `noexcept` (never on allocating/formatting/throwing-delegating functions), omit top-level `const` on by-value parameter declarations, `inline constexpr`, `'\n'` over `std::endl`, no exception-driven internal control flow, and no reserved `_Upper`/`__` identifiers.
- **Exceptions:** Domain errors belong under `argon::argument_parser_exception` (`invalid_configuration`, `parsing_failure`, `type_error`, `lookup_failure`) using static factory helpers.
- **Testing & Doxygen:** White-box test fixtures live in `namespace argon_testing` and are befriended strictly under `#ifdef ARGON_TESTING`. Tag every public symbol with its Doxygen `@ingroup` (`argon-core`, `argon-actions`, `argon-traits`, `argon-exceptions`, `argon-util`).

## Engineering Rules

- **Dedicated build directory:** Build CMake targets in `build-agent/` (never `build/`, so local IDE/user caches stay untouched). Rely on the environment's `CC`/`CXX` variables rather than hardcoding compiler paths.
- **Tests required:** Every code change must pass the full unit test suite, and every new feature, bugfix, or behavior change must add or update `doctest` unit tests in `tests/source/test_*.cpp`.
- **Cross-compiler & build-system parity:** CI compiles with strict warnings (`-Werror -Wall -Wextra -Wcast-align -Wconversion -Wunreachable-code -Wuninitialized -pedantic` on GCC/Clang; `/W4 /WX` on MSVC) and builds examples with both CMake and Bazel. Avoid compiler-specific extensions and keep `BUILD.bazel`, `MODULE.bazel`, and `examples/` in sync when adding/moving headers or changing public APIs.
- **Formatting, linting & license headers:** C++ formatting (`include/`, `tests/` excluding `tests/external/`, `examples/`) follows `.clang-format` (`clang-format-20`); C++ linting follows `.clang-tidy` (`clang-tidy-20`); Python formatting follows `ruff`. Every C++ file under `include/` must begin with the 3-line MIT license header (verified by `scripts/check_license.py`), `/// @file argon/...`, and `#pragma once`.
- **Documentation required:** Any change affecting the public API or user-visible behavior must update Doxygen comments, relevant guides under `docs/pages/argon/` (and `README.md` if applicable), and pass `make build-docs`.
- **Version control:** Prefer `git` and `gh` for GitHub PRs. **Never** work on `master` or `gh-pages`. Read-only commands (`git status`, `git diff`, `git log`, `git branch`, `gh pr view`, `gh pr checks`) are allowed anytime; always ask the user before creating/switching branches, committing, pushing, rebasing, or opening a PR—and **never** run `gh pr merge` (the user merges PRs). Follow the `git-workflow` skill for branching, commit, and PR conventions.

## Workflows (Skills)

Use the project skills under `.agents/skills/` as the single source of truth for step-by-step procedures and commands:

- **`cpp-guidelines`** — Run whenever authoring, refactoring, or reviewing C++ code (naming, C++20 idioms, strict `noexcept`/error contracts, performance/API design, `doctest` conventions).
- **`verify-change`** — Run before finishing any C++ or Python change (build/run `build-agent/` tests & examples, run `clang-tidy` on changed files, check formatting and license headers).
- **`update-docs`** — Run whenever a change affects the public API or user-visible behavior (Doxygen, `@ingroup`, MkDocs guides, `make build-docs`).
- **`bump-version`** — Run when bumping or releasing a version (`CMakeLists.txt`, `Doxyfile`, `MODULE.bazel`, `pyproject.toml`, `scripts/check_version.py`).
- **`git-workflow`** — Run whenever creating branches, committing changes, or opening a GitHub PR (`git` branching model, PR title/description format, `gh` usage).
