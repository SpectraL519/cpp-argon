#!/usr/bin/env python3
"""PreToolUse hook: enforce VCS branch protection and PR merge rules."""

import json
import re
import shlex
import subprocess
import sys
from pathlib import Path

PROTECTED_BRANCHES = {"master", "gh-pages"}
RELEASE_BRANCH_PREFIX = "cpp-argon-v"


def allow() -> None:
    print(json.dumps({"decision": "allow"}))


def deny(reason: str) -> None:
    print(json.dumps({"decision": "deny", "reason": reason}))


def get_current_branch(repo_root: Path) -> str | None:
    result = subprocess.run(
        ["git", "rev-parse", "--abbrev-ref", "HEAD"],
        cwd=repo_root,
        capture_output=True,
        text=True,
        check=False,
    )
    if result.returncode != 0:
        return None
    return result.stdout.strip() or None


def is_inside_repo(raw_path: str, repo_root: Path) -> bool:
    try:
        Path(raw_path).resolve().relative_to(repo_root)
        return True
    except ValueError:
        return False


def split_shell_segments(command: str) -> list[str]:
    return [seg.strip() for seg in re.split(r"&&|\|\||;|\n|\|", command) if seg.strip()]


def is_protected_ref(ref: str) -> bool:
    # Handle refspecs like HEAD:master, +master, refs/heads/master
    cleaned = ref.lstrip("+")
    target = cleaned.split(":", 1)[-1]
    if target.startswith("refs/heads/"):
        target = target[len("refs/heads/") :]
    return target in PROTECTED_BRANCHES


def is_release_ref(ref: str) -> bool:
    cleaned = ref.lstrip("+")
    target = cleaned.split(":", 1)[-1]
    if target.startswith("refs/heads/"):
        target = target[len("refs/heads/") :]
    return target.startswith(RELEASE_BRANCH_PREFIX)


def check_command(command: str, current_branch: str | None) -> str | None:
    for segment in split_shell_segments(command):
        try:
            tokens = shlex.split(segment)
        except ValueError:
            tokens = segment.split()

        if not tokens:
            continue

        # Block `gh pr merge` unconditionally.
        if (
            len(tokens) >= 3
            and tokens[0] == "gh"
            and tokens[1] == "pr"
            and tokens[2] == "merge"
        ):
            return (
                "Agents must never run `gh pr merge`. Open the PR with `gh pr create` "
                "and let the user review and squash-merge it."
            )

        if tokens[0] != "git":
            continue

        # Find the git subcommand (skip global flags like -C <dir>, -c k=v).
        subcmd_idx = None
        i = 1
        while i < len(tokens):
            tok = tokens[i]
            if tok in {"-C", "-c", "--git-dir", "--work-tree"}:
                i += 2
                continue
            if tok.startswith("-"):
                i += 1
                continue
            subcmd_idx = i
            break

        if subcmd_idx is None:
            continue

        subcmd = tokens[subcmd_idx]
        subargs = tokens[subcmd_idx + 1 :]

        if subcmd == "commit" and current_branch in PROTECTED_BRANCHES:
            return (
                f"Cannot run `git commit` on protected branch '{current_branch}'. "
                "Propose a feature branch name and base branch to the user first."
            )

        if subcmd == "push":
            if current_branch in PROTECTED_BRANCHES:
                return (
                    f"Cannot run `git push` while on protected branch '{current_branch}'. "
                    "Use a feature branch and open a Pull Request instead."
                )

            is_force = any(
                arg in {"-f", "--force", "--force-with-lease"}
                or arg.startswith("--force-with-lease=")
                or (not arg.startswith("-") and arg.startswith("+"))
                for arg in subargs
            )
            positional = [arg for arg in subargs if not arg.startswith("-")]
            # positional[0] is usually remote (e.g. origin); remaining args are refspecs
            refspecs = positional[1:] if len(positional) > 1 else []

            if any(is_protected_ref(ref) for ref in refspecs):
                return (
                    "Cannot push directly to protected branch `master` or `gh-pages`. "
                    "Push a feature branch and open a Pull Request instead."
                )

            if is_force and (
                (current_branch and current_branch.startswith(RELEASE_BRANCH_PREFIX))
                or any(is_protected_ref(ref) or is_release_ref(ref) for ref in refspecs)
            ):
                return "Force-pushing to `master`, `gh-pages`, or `cpp-argon-v*` is blocked."

    return None


def main() -> None:
    try:
        payload = json.load(sys.stdin)
    except Exception:
        allow()
        return

    tool_call = payload.get("toolCall") or {}
    tool_name = tool_call.get("name") or ""
    args = tool_call.get("args") or {}

    repo_root = Path(__file__).resolve().parents[2]
    current_branch = get_current_branch(repo_root)

    if tool_name in {"edit_file", "write_file"}:
        raw_path = args.get("Path") or args.get("path") or ""
        if (
            raw_path
            and is_inside_repo(raw_path, repo_root)
            and current_branch in PROTECTED_BRANCHES
        ):
            deny(
                f"Cannot edit repository files while on protected branch '{current_branch}'. "
                "Propose a feature branch name and base branch to the user first (see the git-workflow skill)."
            )
            return

    if tool_name == "run_command":
        command = args.get("CommandLine") or args.get("commandLine") or ""
        if command:
            reason = check_command(command, current_branch)
            if reason:
                deny(reason)
                return

    allow()


if __name__ == "__main__":
    main()
