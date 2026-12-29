#!/usr/bin/env python3
"""Enforce the four controller workstreams and repository-wide Markdown navigation."""
from pathlib import Path
import re
import subprocess
from urllib.parse import unquote

ROOT = Path(__file__).resolve().parents[2]
TARGETS = {"7060", "7060-7427-hybrid", "7427", "blackbox"}
ROOT_FILES = {"README.md", "AGENTS.md", ".gitignore"}
def verify():
    tracked = subprocess.check_output(["git", "ls-files", "-z"], cwd=ROOT).decode().split("\0")
    errors = []
    for target in sorted(TARGETS):
        if not (ROOT / target / "README.md").is_file():
            errors.append(f"Missing workstream index: {target}/README.md")
    for name in filter(None, tracked):
        p = Path(name)
        if p.parts[0] not in (TARGETS | {".github"}) and name not in ROOT_FILES:
            errors.append(f"Unclassified repository-root path: {name}")
        if p.suffix.lower() != ".md":
            continue
        f = ROOT / p
        text = re.sub(r"^```.*?^```", "", f.read_text(encoding="utf-8"), flags=re.M | re.S)
        for target in re.findall(r"\]\(([^)]+)\)", text):
            if target.startswith(("http://", "https://", "mailto:", "#")):
                continue
            target = unquote(target.split("#")[0].strip("<>"))
            if not (f.parent / target).exists():
                errors.append(f"Broken relative link: {name} -> {target}")
    return errors

if __name__ == "__main__":
    errors = verify()
    if errors:
        print("\n".join(errors))
        raise SystemExit(1)
    print("Four workstreams and repository-wide Markdown navigation verified.")
