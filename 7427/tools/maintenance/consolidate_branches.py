#!/usr/bin/env python3
"""One-shot remote branch consolidation. Default: dry run. Requires authenticated Git."""
import argparse
import json
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "docs/audit/branch_consolidation_2026-12-06.json"

def git(*args):
    return subprocess.check_output(["git", *args], cwd=ROOT, text=True).strip()

def require(ok, message):
    if not ok:
        raise SystemExit(message)

def refs(pattern):
    return {ref: sha for sha, ref in (line.split("\t", 1)
            for line in git("ls-remote", "origin", pattern).splitlines() if line)}

def ancestor(a, b):
    return subprocess.run(["git", "merge-base", "--is-ancestor", a, b], cwd=ROOT).returncode == 0

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--apply", action="store_true",
                        help="create archive tags and delete verified branch refs atomically")
    args = parser.parse_args()
    m = json.loads(MANIFEST.read_text())
    url = git("remote", "get-url", "origin").removesuffix(".git")
    require(url in {"https://github.com/" + m["repository"], "git@github.com:" + m["repository"],
                    "ssh://git@github.com/" + m["repository"]}, "Unexpected origin: " + url)
    git("fetch", "--prune", "origin", "+refs/heads/*:refs/remotes/origin/*")
    heads = refs("refs/heads/*")
    tags = refs("refs/tags/archive/*")
    def tip(name):
        sha = heads.get("refs/heads/" + name)
        require(sha, "Missing branch: " + name)
        require(git("rev-parse", "refs/remotes/origin/" + name) == sha,
                "Remote changed after fetch: " + name)
        return sha
    canonical = tip(m["canonical"])
    main_tip = tip("main")
    require(ancestor(m["required_canonical_ancestor"], canonical), "Canonical history changed")
    require(ancestor(m["required_main_ancestor"], main_tip), "Main history changed")
    targets = {}
    for name, sha in m["integrated"].items():
        if "refs/heads/" + name not in heads:
            require(ancestor(sha, canonical), "Missing integrated branch not preserved: " + name)
            continue
        require(tip(name) == sha and ancestor(sha, canonical), "Re-audit changed branch: " + name)
        targets[name] = sha
    tag_specs = []
    archived = {}
    for name, item in m["archive"].items():
        ref = "refs/tags/" + item["tag"]
        sha = item["sha"]
        if ref in tags:
            require(tags[ref] == sha, "Archive tag collision: " + ref)
        else:
            require(tip(name) == sha, "Archive source changed: " + name)
            tag_specs.append(sha + ":" + ref)
        archived[name] = sha
        if "refs/heads/" + name in heads:
            require(tip(name) == sha, "Archive source changed: " + name)
            targets[name] = sha
    for name, item in m["redundant"].items():
        sha = item["sha"]
        destination = item["retained_in"]
        preserved = main_tip if destination == "main" else archived[destination]
        require(ancestor(sha, preserved), "Redundant branch not preserved: " + name)
        if "refs/heads/" + name in heads:
            require(tip(name) == sha, "Re-audit changed branch: " + name)
            targets[name] = sha
    name = m["maintenance_branch"]
    if "refs/heads/" + name in heads:
        sha = tip(name)
        require(ancestor(sha, canonical), "Merge consolidation PR before pruning")
        targets[name] = sha
    unknown = set(heads) - {"refs/heads/" + n for n in targets} - {
        "refs/heads/main", "refs/heads/" + m["canonical"]}
    require(not unknown, "Unexpected branch(es), audit first: " + ", ".join(sorted(unknown)))
    print("Retain: main, " + m["canonical"])
    for spec in tag_specs:
        print("Archive:", spec)
    for name, sha in targets.items():
        print("Delete:", name, sha)
    if not args.apply:
        print("Dry run only. Re-run with --apply after reviewing this plan.")
        return
    if not targets and not tag_specs:
        print("Already consolidated.")
        return
    require(refs("refs/heads/*") == heads, "Remote heads changed; rerun audit")
    require(refs("refs/tags/archive/*") == tags, "Archive refs changed; rerun audit")
    leases = ["--force-with-lease=refs/heads/" + n + ":" + s for n, s in targets.items()]
    deletions = [":refs/heads/" + n for n in targets]
    # Archive creation and deletion must succeed together; no non-atomic fallback.
    print(git("push", "--atomic", *leases, "origin", *tag_specs, *deletions))
    after = refs("refs/heads/*")
    final_tags = refs("refs/tags/archive/*")
    require(all(final_tags.get("refs/tags/" + x["tag"]) == x["sha"]
                for x in m["archive"].values()), "Archive verification failed")
    require(all("refs/heads/" + n not in after for n in targets), "Deletion verification failed")
    print("Verified remaining branches:", ", ".join(sorted(after)))

if __name__ == "__main__":
    main()
