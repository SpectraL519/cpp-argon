---
name: verify-change
description: >-
  Use before finishing any C++ or Python code change in cpp-argon to build and
  run CMake unit tests and examples in build-agent/, verify clang-format-18 and
  ruff formatting, and validate MIT license headers.
---

# Verify Change

Run this checklist before concluding any code change in `cpp-argon`.

## 1. Confirm Test Coverage
- Review modified/added behavior in `include/argon/` and verify that corresponding unit tests exist in `tests/source/test_*.cpp`.
- If a public API or behavior changed without new/updated tests, add tests before proceeding.

## 2. Build & Run Unit Tests and Examples (CMake)
Build in the dedicated `build-agent/` directory (CMake automatically picks up the environment's `CC`/`CXX` compilers):
```bash
cmake -B build-agent -DBUILD_TESTS=ON -DBUILD_EXAMPLES=ON
cmake --build build-agent -j
./build-agent/tests/run_uts
```
- All tests must pass with zero compiler warnings (CI enforces `-Werror` / `/WX`).
- If new headers or examples were added or moved, verify `BUILD.bazel` and `MODULE.bazel` stay in sync with `CMakeLists.txt`.

## 3. Check Formatting
- C++ formatting (`clang-format-18`, covers `include/`, `tests/` excluding `tests/external/`, and `examples/`):
  ```bash
  uv run python scripts/format.py --check -exe clang-format-18
  ```
  To auto-fix:
  ```bash
  uv run python scripts/format.py -exe clang-format-18
  ```
- Python formatting (`ruff`):
  ```bash
  uv run ruff format --check
  ```
  To auto-fix:
  ```bash
  uv run ruff format
  ```

## 4. Check License Headers
```bash
uv run python scripts/check_license.py
```
- Every header under `include/` must start with the exact 3-line MIT license header defined in `scripts/check_license.py`.

## 5. Documentation Check (if applicable)
- If the change affects the public API or user-visible behavior, activate the `update-docs` skill and run `make build-docs`.
