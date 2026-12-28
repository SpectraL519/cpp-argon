---
name: verify-change
description: >-
  Use before finishing any C++ or Python code change in cpp-argon to build and
  run CMake unit tests and examples in build-agent/, run clang-tidy on changed
  C++ files, verify clang-format-20 and ruff formatting, and validate MIT
  license headers.
---

# Verify Change

Run this checklist before concluding any code change in `cpp-argon`.

## 1. Confirm Test Coverage
- Review modified/added behavior in `include/argon/` and verify that corresponding unit tests exist in `tests/source/test_*.cpp`.
- If a public API or behavior changed without new/updated tests, add tests before proceeding.

## 2. Build & Run Unit Tests and Examples (CMake)
Build in the dedicated `build-agent/` directory (CMake automatically picks up the environment's `CC`/`CXX` compilers, and exports `compile_commands.json` for `clang-tidy`):
```bash
cmake -B build-agent -DBUILD_TESTS=ON -DBUILD_EXAMPLES=ON -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build-agent -j
./build-agent/tests/run_uts
```
- All tests must pass with zero compiler warnings (CI enforces `-Werror` / `/WX`).
- If new headers or examples were added or moved, verify `BUILD.bazel` and `MODULE.bazel` stay in sync with `CMakeLists.txt`.

## 3. Run Static Analysis (`clang-tidy-20`) on Changed C++ Files
If C++ files under `include/`, `tests/`, or `examples/` were modified, run `clang-tidy-20` against the generated `build-agent/compile_commands.json` on the affected translation units (for header edits, pass the corresponding test `.cpp` file(s) that include the header):
```bash
clang-tidy-20 -p build-agent <changed_or_covering_cpp_files...>
```
Or run across the whole project in parallel (matches CI's `lint` job):
```bash
run-clang-tidy-20 -p build-agent -clang-tidy-binary clang-tidy-20 -warnings-as-errors='*' -j "$(nproc)" -quiet
```
- Fix all warnings introduced by your changes (rules are configured in `.clang-tidy`).

## 4. Check Formatting
- C++ formatting (`clang-format-20`, covers `include/`, `tests/` excluding `tests/external/`, and `examples/`):
  ```bash
  uv run python scripts/format.py --check -exe clang-format-20
  ```
  To auto-fix:
  ```bash
  uv run python scripts/format.py -exe clang-format-20
  ```
- Python formatting (`ruff`):
  ```bash
  uv run ruff format --check
  ```
  To auto-fix:
  ```bash
  uv run ruff format
  ```

## 5. Check License Headers
```bash
uv run python scripts/check_license.py
```
- Every header under `include/` must start with the exact 3-line MIT license header defined in `scripts/check_license.py`.

## 6. Documentation Check (if applicable)
- If the change affects the public API or user-visible behavior, activate the `update-docs` skill and run `make build-docs`.
