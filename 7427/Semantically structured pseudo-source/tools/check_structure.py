"""Parallel source organization/provenance gate; not a semantic proof."""
import csv
import json
from pathlib import Path
import subprocess
import sys
from admission import validate_admissions

HERE = Path(__file__).resolve().parents[1]
ROOT = HERE.parent

def rows(path):
    with path.open(newline="", encoding="utf-8") as stream:
        return list(csv.DictReader(stream))

def main():
    baseline = json.loads((HERE / "audit/baseline.json").read_text())
    tree = subprocess.check_output(["git", "rev-parse", "HEAD:./pseudo-source"],
                                   cwd=ROOT, text=True).strip()
    assert tree == baseline["legacy_pseudo_source_tree"], "legacy tree changed"
    routines = rows(HERE / "audit/legacy_routine_migration.csv")
    entries = rows(HERE / "audit/resident_entry_migration.csv")
    original = rows(ROOT / "pseudo-source/routine_index.csv")
    orig_entries = rows(ROOT / "maps/audit/factory_function_inventory.csv")
    assert len(routines) == baseline["legacy_routines"] == len(original)
    assert len(entries) == baseline["resident_entries"] == len(orig_entries)
    assert len({r["routine"] for r in routines}) == len(routines)
    assert {r["routine"] for r in routines} == {r["routine"] for r in original}
    assert len({r["entry"] for r in entries}) == len(entries)
    assert {r["entry"] for r in entries} == {r["entry"] for r in orig_entries}
    modules = rows(HERE / "module_index.csv")
    allowed = {"pending_review", "draft", "scoped_verified", "semantic_reviewed"}
    assert len({r["module_id"] for r in modules}) == len(modules)
    paths = {r["path"] for r in modules}
    assert len(paths) == len(modules)
    for row in modules:
        assert row["status"] in allowed
        assert row["scope"] and row["evidence"] and row["legacy_context"]
        path = (HERE / row["path"]).resolve()
        assert path.is_relative_to(HERE.resolve()) and path.is_file()
        assert row["status"] != "scoped_verified" or row["open_scope"]
    actual = {p.relative_to(HERE).as_posix() for p in (HERE / "modules").rglob("*.pseudo.c")}
    assert actual == paths, "unindexed or missing module"
    for row in routines + entries:
        assert row["migration_status"] in allowed
        if row["migration_status"] != "pending_review":
            assert row["new_module"] in paths
    # Independent full-fidelity gate stays distinct from scoped admission.
    sys.path.insert(0, str(ROOT / "tools/source_fidelity"))
    from check import catalog, validate, LEDGER
    universe = catalog(ROOT)
    fully_reviewed = validate(ROOT, universe, json.loads((ROOT / LEDGER).read_text()))
    admissions = validate_admissions(ROOT, HERE, modules,
        json.loads((HERE / "audit/admission_reviews.json").read_text()), universe, fully_reviewed)
    for row in routines + entries:
        if row["migration_status"] != "pending_review":
            assert row["migration_status"] in {"scoped_verified", "semantic_reviewed"}
            assert row["migration_status"] == next(m["status"] for m in modules if m["path"] == row["new_module"])
    print(f"Mandatory semantic admissions: {admissions}/{len(modules)}")
    print(f"Legacy tree preserved: {tree}")
    print(f"Migration inventory: {len(routines)} routines; {len(entries)} resident entries; {len(modules)} new modules")
    print("Structural check only; semantic review is independent.")

if __name__ == "__main__":
    main()
