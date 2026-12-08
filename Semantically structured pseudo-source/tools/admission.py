"""Mandatory content-bound semantic admission gate, not a semantic oracle."""
import hashlib
import json
from pathlib import Path


def blob_id(path):
    raw = path.read_bytes()
    return hashlib.sha1(b"blob " + str(len(raw)).encode("ascii") + b"\0" + raw).hexdigest()


def nonempty(value):
    return isinstance(value, str) and bool(value.strip())


def require(condition, message):
    if not condition:
        raise ValueError(message)


def validate_admissions(root, directory, modules, ledger, universe, fully_reviewed):
    require(ledger.get("schema") == 1 and isinstance(ledger.get("reviews"), list),
            "invalid admission ledger")
    records = {}
    for review in ledger["reviews"]:
        key = review.get("module_id")
        require(nonempty(key) and key not in records, "duplicate or missing review identity")
        records[key] = review
    require(set(records) == {m["module_id"] for m in modules},
            "missing or orphaned semantic admission review")
    for module in modules:
        key = module["module_id"]
        review = records[key]
        require(module["status"] in {"scoped_verified", "semantic_reviewed"},
                "unreviewed module cannot be admitted: " + key)
        require(review.get("status") == module["status"] and review.get("scope") == module["scope"],
                "review scope/status differs from module: " + key)
        require(review.get("module_blob") == blob_id(directory / module["path"]),
                "stale module review: " + key)
        for field in ("reviewer", "findings", "decision"):
            require(nonempty(review.get(field)), "missing review " + field + ": " + key)
        require(review.get("open_scope") == module["open_scope"], "open scope mismatch: " + key)
        targets = review.get("targets")
        require(isinstance(targets, list) and bool(targets) and len(set(targets)) == len(targets)
                and all(t in universe for t in targets), "missing or invalid review targets: " + key)
        require(any(t.startswith(("instruction:", "alternate:")) for t in targets),
                "review must identify factory instruction PCs: " + key)
        sources = review.get("sources")
        require(isinstance(sources, list) and bool(sources), "missing review sources: " + key)
        has_factory = False
        for source in sources:
            p = (root / source["path"]).resolve()
            require(p.is_relative_to(root.resolve()) and p.is_file(), "missing or unsafe review source")
            require(blob_id(p) == source["blob"], "stale review source: " + source["path"])
            if source["path"].startswith("maps/structure/") and "rom_evidence" in source["path"]:
                has_factory = True
        require(has_factory, "review requires recorded factory byte evidence: " + key)
        if module["status"] == "scoped_verified":
            require(nonempty(module["open_scope"]), "scoped admission must declare limits")
        else:
            require(not module["open_scope"], "complete review cannot retain open scope")
            require(set(targets) <= fully_reviewed,
                    "full semantic status lacks independent fidelity ledger evidence: " + key)
    return len(records)
