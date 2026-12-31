---
name: update-docs
description: >-
  Use whenever a code change affects the cpp-argon public API or user-visible
  behavior to update Doxygen comments, MkDocs user guides, concept docs, and
  verify the full documentation build with make build-docs.
---

# Update Documentation

Follow these steps whenever a change affects the public API (`include/argon/`, outside `detail/`) or any user-visible library behavior.

## 1. Update Doxygen Comments in Headers
- Use `///` Doxygen comments (`@brief`, `@param`, `@tparam`, `@return`, `@throws`, `@note`, etc.) matching the style in `include/argon/`.
- Ensure every new public header has `/// @file argon/<path>.hpp`.
- Assign new public classes, structs, functions, concepts, and enums to the appropriate `@ingroup` defined in `docs/config/groups.dox`:
  - `argon-core` — parser, argument, groups, naming, cardinality, config
  - `argon-actions` — action tags, predefined actions, validation factories
  - `argon-traits` — type traits and C++20 concepts (`argon::traits`)
  - `argon-exceptions` — exception hierarchy
  - `argon-util` — public utility helpers

## 2. Update User Guides
Check and update the relevant MkDocs pages under `docs/pages/argon/`:
- `quick_start.md` — basic usage / onboarding examples
- `parser_cfg.md` — parser configuration, help formatting, styling
- `arguments.md` — positional/optional arguments, flags, actions, nargs, defaults
- `groups.md` — argument groups and mutual exclusion
- `parsing.md` — parsing flow, value retrieval, error handling
- `subparsers.md` — subparser setup and dispatch

Also check:
- `README.md` if high-level features or quick-start snippets changed.
- `docs/config/concepts.json` if a new concept namespace/group was introduced.
- `mkdocs.yml` if a new guide page was added.

## 3. Build and Verify Documentation
Run the strict CI documentation build:
```bash
make build-docs
```
This runs:
1. `doxygen Doxyfile`
2. `uv run python docs/scripts/gen_concept_docs.py --config docs/config/concepts.json --xml documentation/xml --out docs/pages/api`
3. `uv run mkdocs build --strict`

Fix any broken cross-references, missing `@file`/`@ingroup` tags, or MkDocs strict warnings before finishing.
