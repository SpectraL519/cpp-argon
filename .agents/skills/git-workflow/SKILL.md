---
name: git-workflow
description: >-
  Use whenever performing git or GitHub PR workflows in cpp-argon: choosing a
  base branch, naming a feature/fix/major-version branch, committing changes, or
  drafting and opening a pull request with gh.
---

# CPP-ARGON Git & GitHub Workflow

## Protected Branches (Hard Rule)

- **Never** edit files, commit, or push directly to `master` or `gh-pages`.
- This is enforced mechanically by the `vcs-guard` `PreToolUse` hook in `.agents/hooks.json`.
- If currently on `master` (or `gh-pages`) when asked to implement a change, **stop and propose** a branch name and base branch to the user before editing any files.

## Autonomy Boundaries

- **Always allowed (read-only):** `git status`, `git diff`, `git log`, `git branch`, `gh pr view`, `gh pr checks`, `gh pr list`.
- **Ask the user first:** creating/switching branches, committing, pushing, rebasing, or opening a PR (`gh pr create`).
- **Never run:** `gh pr merge` (the user always reviews and merges PRs themselves) or force-push to `master`, `gh-pages`, or `cpp-argon-v*`.

## Branching Model

1. **Major version development:**
   - Developed on a `cpp-argon-v<N>` branch (e.g., `cpp-argon-v5`).
   - Once complete, the `cpp-argon-v<N>` branch is **rebased onto `master`**.
2. **Complex (multi-PR) minor-version feature:**
   - Developed on a dedicated parent feature branch (branched from `master` or the active `cpp-argon-v<N>` branch).
   - Individual sub-PRs target this parent feature branch; once complete, the parent branch is **squash-merged or rebased** (depending on the feature) onto `master` or `cpp-argon-v<N>`.
3. **Standard feature, bugfix, or chore:**
   - Developed on a short **kebab-case** branch (e.g., `help-style`, `err-msg`, `parser-getters`) created from `master`, the active `cpp-argon-v<N>` branch, or the parent complex-feature branch.
   - Merged via a **squash-merged Pull Request** on GitHub.

## Pull Request & Commit Conventions

Match the repository's history:

- **PR Title:** Concise Title Case or Sentence Case summary of the feature/change (no `feat:`/`fix:` prefix, no PR number).
  - Example: `Help Message Styling`
  - Example: `Value and state getters for arguments and argument groups`
- **PR Description:** An itemized bullet list (`- ...`) in past tense covering all important/impactful changes, referencing key types, classes, or files in backticks.
  - Example:
    ```markdown
    - Added new `rgb_color` and `text_style` types
    - Extended `format_config` with `{base,header,arg,param}_style` members
    - Aligned `help_builder` and `argument_parser` to apply text styling options to help output
    ```
  - Exception: If there is only one important/impactful change in the PR, the bullet can be omited.
- **Squash-merge commit title:** Same as the PR title, **without** the `(#PR)` suffix. Since the user merges PRs manually, include the intended squash commit title in your reply when opening a PR.

## Opening a Pull Request (with `gh`)

Before opening a PR:
1. Ensure all checks in the `verify-change` skill (and `update-docs` if applicable) pass.
2. Confirm the target base branch (`master`, `cpp-argon-v<N>`, or parent feature branch) and PR title/body with the user.
3. Push the feature branch and open the PR:
   ```bash
   git push -u origin <branch-name>
   gh pr create --base <base-branch> --title "<PR Title>" --body "<bulleted description>"
   ```
4. Share the PR URL and confirm that the user will review and squash-merge it (using the PR title without `(#PR)`).
