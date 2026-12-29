"""Live migration and fidelity counts, not firmware readiness."""
import csv
import json
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parents[1]
ROOT = HERE.parent
sys.path.insert(0, str(ROOT / "tools/source_fidelity"))
from check import catalog, validate, LEDGER
from admission import validate_admissions

def rows(path):
    with path.open(newline="") as stream:
        return list(csv.DictReader(stream))

def main():
    baseline = json.loads((HERE / "audit/baseline.json").read_text())
    routines = rows(HERE / "audit/legacy_routine_migration.csv")
    entries = rows(HERE / "audit/resident_entry_migration.csv")
    modules = rows(HERE / "module_index.csv")
    ledger = json.loads((HERE / "audit/admission_reviews.json").read_text())
    universe = catalog(ROOT)
    reviewed = validate(ROOT, universe, json.loads((ROOT / LEDGER).read_text()))
    validate_admissions(ROOT, HERE, modules, ledger, universe, reviewed)
    ins = {t for r in ledger["reviews"] for t in r["targets"] if t.startswith(("instruction:", "alternate:"))}
    done = {"scoped_verified", "semantic_reviewed"}
    r = sum(x["migration_status"] in done for x in routines)
    e = sum(x["migration_status"] in done for x in entries)
    metrics = [
        ("Legacy routine migration", r, len(routines)),
        ("Resident entry migration", e, len(entries)),
        ("Combined inventory migration", r+e, len(routines)+len(entries)),
        ("Rooted scoped instruction admission", sum(t.startswith("instruction:") for t in ins), baseline["rooted_instructions"]),
        ("Alternate scoped instruction admission", sum(t.startswith("alternate:") for t in ins), baseline["alternate_instructions"]),
        ("Unique instruction admission", len(ins), baseline["rooted_instructions"]+baseline["alternate_instructions"]),
        ("Formal source review units (all kinds)", len(reviewed), len(universe)),
    ]
    print("| Metric | Reviewed | Total | Percent |")
    print("|---|---:|---:|---:|")
    for label, n, total in metrics:
        print(f"| {label} | {n} | {total} | {100*n/total:.2f}% |")
    print("\nModule statuses:", dict(Counter(m["status"] for m in modules)))
    print("\nNo metric is a whole-firmware behavioral equivalence certificate.")

if __name__ == "__main__":
    main()
