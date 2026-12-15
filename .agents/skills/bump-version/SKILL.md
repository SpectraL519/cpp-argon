---
name: bump-version
description: >-
  Use when bumping or releasing a new version of cpp-argon to keep version
  numbers synchronized across CMakeLists.txt, Doxyfile, MODULE.bazel, and
  pyproject.toml, and verify with scripts/check_version.py.
---

# Bump Version

`cpp-argon` tracks its project version in four files, all validated by `scripts/check_version.py`.

## 1. Update All Four Version Locations
Update the version string (e.g., `5.0.0` -> `5.1.0`) in:
1. `CMakeLists.txt` — `project(cpp-argon VERSION <version> ...)`
2. `Doxyfile` — `PROJECT_NUMBER = <version>`
3. `MODULE.bazel` — `module(name = ..., version = "<version>")`
4. `pyproject.toml` — `[project] version = "<version>"`

## 2. Verify Version Synchronization
```bash
uv run python scripts/check_version.py
```
The script exits `0` and prints the unified version on stdout if all four files match; otherwise it reports any mismatch.

## 3. Verify Formatting & Docs
- Run `uv run python scripts/format.py --check -exe clang-format-18` if any C++ files were touched.
- Run `make build-docs` to confirm Doxygen and MkDocs build cleanly with the new version.
