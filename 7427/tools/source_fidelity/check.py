"""Independent source-review ledger. Not a behavioral equivalence proof."""
import argparse
import csv
import hashlib
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[2]
MAPS = {
    "instruction": ("maps/structure/factory_global_instructions.csv", ("pc",)),
    "edge": ("maps/structure/factory_global_control_edges.csv", ("pc", "target", "kind")),
    "entry": ("maps/audit/factory_function_inventory.csv", ("entry",)),
    "external": ("maps/audit/external_frontier_inventory.csv", ("pc", "target")),
    "alternate": ("maps/audit/unrooted_alternate_inventory.csv", ("pc",)),
    "vector": ("maps/structure/factory_global_vectors.csv", ("vector_address",)),
    "region": ("maps/structure/factory_global_regions.csv", ("start", "end_exclusive")),
}
LEDGER = "docs/audit/source_fidelity_reviews.json"


def digest(data):
    return hashlib.sha256(data).hexdigest()


def row_hash(row):
    return digest(json.dumps(row, sort_keys=True, separators=(",", ":")).encode())


def catalog(root):
    result = {}
    for kind, (name, fields) in MAPS.items():
        with (root / name).open(newline="", encoding="utf-8") as stream:
            rows = list(csv.DictReader(stream))
        if not rows:
            raise ValueError("empty map: " + name)
        for row in rows:
            if None in row or any(value is None for value in row.values()):
                raise ValueError("malformed CSV row in " + name)
            key = kind + ":" + ":".join(row[field] for field in fields)
            if key in result:
                raise ValueError("duplicate map identity: " + key)
            result[key] = row_hash(row)
    return result


def nonempty(value):
    return isinstance(value, str) and bool(value.strip())


def validate(root, universe, ledger):
    if ledger.get("schema") != 1 or not isinstance(ledger.get("reviews"), list):
        raise ValueError("unsupported review ledger")
    seen = set()
    for review in ledger["reviews"]:
        if not all(nonempty(review.get(k)) for k in ("reviewer", "rationale")):
            raise ValueError("reviewer and substantive rationale required")
        targets = review.get("targets")
        sources = review.get("sources")
        if not isinstance(targets, dict) or not targets or not isinstance(sources, list) or not sources:
            raise ValueError("review requires targets and source evidence")
        for key, expected in targets.items():
            if key in seen:
                raise ValueError("duplicate reviewed identity: " + key)
            if key not in universe or universe[key] != expected:
                raise ValueError("unknown or stale map row: " + key)
            seen.add(key)
        for source in sources:
            relative = Path(source["path"])
            if relative.is_absolute() or ".." in relative.parts:
                raise ValueError("source must be inside repository")
            path = (root / relative).resolve()
            if not path.is_relative_to(root.resolve()) or not path.is_file():
                raise ValueError("missing or unsafe source evidence: " + str(relative))
            raw = path.read_bytes()
            if digest(raw) != source["sha256"]:
                raise ValueError("stale source evidence: " + str(relative))
            first, last = source["first_line"], source["last_line"]
            if type(first) is not int or type(last) is not int or not 1 <= first <= last <= len(raw.decode("utf-8").splitlines()):
                raise ValueError("invalid source line span: " + str(relative))
    return seen


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--catalog", action="store_true", help="emit exact map row keys and hashes")
    parser.add_argument("--require-complete", action="store_true", help="exit 1 if any recorded review unit is open")
    args = parser.parse_args()
    try:
        universe = catalog(ROOT)
        if args.catalog:
            print(json.dumps(universe, indent=2, sort_keys=True))
            return 0
        ledger = json.loads((ROOT / LEDGER).read_text(encoding="utf-8"))
        seen = validate(ROOT, universe, ledger)
        for kind in MAPS:
            keys = {key for key in universe if key.startswith(kind + ":")}
            print(f"{kind}: {len(keys & seen)}/{len(keys)} reviewed")
        remaining = set(universe) - seen
        print("INCOMPLETE" if remaining else "RECORDED REVIEW COVERAGE CLOSED",
              f"({len(remaining)} open units); not a firmware equivalence certificate")
        return int(bool(remaining) and args.require_complete)
    except (OSError, ValueError, KeyError, TypeError, AttributeError) as exc:
        print("INVALID:", exc, file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())
