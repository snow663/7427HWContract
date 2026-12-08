"""Recompute source-reference coverage from the repository; not semantic proof."""
import argparse
from collections import Counter, defaultdict
import csv
import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[2]


def rows(name):
    with (ROOT / name).open(newline="", encoding="utf-8") as f:
        return list(csv.DictReader(f))


def anchors(reference):
    spans = [(int(a, 16), int(b, 16)) for a, b in
             re.findall(r"([0-9A-F]{4})\.\.([0-9A-F]{4})", reference)]
    starts = {a for a, _ in spans}
    lead = re.match(r"([0-9A-F]{4})(?=[:., ]|$)", reference)
    if lead:
        starts.add(int(lead.group(1), 16))
    starts.update(int(a, 16) for a in
                  re.findall(r"->\s*([0-9A-F]{4})(?=[:., ]|$)", reference))
    return starts, spans


def write_csv(path, fieldnames, data):
    with path.open("w", newline="", encoding="utf-8") as f:
        writer = csv.DictWriter(f, fieldnames=fieldnames)
        writer.writeheader()
        writer.writerows(data)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--out", type=Path, default=Path("build/source-fidelity-baseline"))
    args = parser.parse_args()
    instructions = rows("maps/structure/factory_global_instructions.csv")
    by_pc = {int(row["pc"], 16): row for row in instructions}
    if len(by_pc) != len(instructions):
        raise ValueError("duplicate instruction starts")
    index = rows("pseudo-source/routine_index.csv")
    claims = rows("maps/audit/C_source_claim_inventory.csv")
    entries = rows("maps/audit/factory_function_inventory.csv")
    tests = rows("maps/audit/equivalence_test_inventory.csv")
    if len({row["routine"] for row in index}) != len(index):
        raise ValueError("duplicate routine index")
    by_routine = {row["routine"]: row for row in claims}
    mapped = defaultdict(set)
    exact = set()
    nonboundary = set()
    spans_count = 0
    group_pcs = defaultdict(set)
    group_routines = Counter()
    group_tests = Counter()
    missing_definitions = []
    for row in index:
        name = row["routine"]
        path = ROOT / "pseudo-source" / row["file"]
        if not path.is_file():
            raise ValueError("indexed source absent: " + str(path))
        code = re.sub(r"/\*.*?\*/|//[^\n]*", "", path.read_text(encoding="utf-8"), flags=re.S)
        if not re.search(r"\b" + re.escape(name) + r"\s*\([^;{}]*\)\s*\{", code):
            missing_definitions.append(name)
        starts, spans = anchors(row["reference"])
        group = Path(row["file"]).parts[1]
        group_routines[group] += 1
        group_tests[group] += bool(by_routine.get(name, {}).get("ROM_suite_C_references_not_coverage"))
        spans_count += bool(spans)
        local = set(by_pc).intersection(starts)
        exact.update(local)
        for lo, hi in spans:
            inside = {pc for pc in by_pc if lo <= pc <= hi}
            local.update(inside)
            if row["status"] != "dependency_boundary":
                nonboundary.update(inside)
        group_pcs[group].update(local)
        for pc in local:
            mapped[pc].add(name)
    region_bytes = Counter()
    for row in rows("maps/structure/factory_global_regions.csv"):
        region_bytes[row["classification"]] += int(row["byte_count"])
    categories = Counter(row["classification"] for row in entries)
    summary = {
        "rooted_instruction_starts": len(by_pc),
        "referenced_instruction_starts": len(mapped),
        "referenced_percent_not_semantic_accuracy": round(100 * len(mapped) / len(by_pc), 4),
        "unreferenced_instruction_starts": len(by_pc) - len(mapped),
        "nonboundary_span_instruction_starts": len(nonboundary),
        "exact_start_anchors": len(exact),
        "indexed_routines": len(index),
        "routines_with_spans": spans_count,
        "definition_scan_needs_review": sorted(missing_definitions),
        "resident_entries": len(entries),
        "legacy_entry_classifications": dict(categories),
        "alternate_instruction_starts": len(rows("maps/audit/unrooted_alternate_inventory.csv")),
        "external_frontiers": len(rows("maps/audit/external_frontier_inventory.csv")),
        "registered_rom_c_suites": sum(row["evidence_class"] == "factory_instructions_vs_host_C" for row in tests),
        "routines_with_suite_source_references": sum(bool(row["ROM_suite_C_references_not_coverage"]) for row in claims),
        "entries_with_suite_source_references": sum(bool(row["ROM_suite_C_references_not_execution_coverage"]) for row in entries),
        "region_bytes": dict(region_bytes),
        "subsystems": {name: {"routines": n, "claimed_pcs": len(group_pcs[name]),
                             "routines_with_suite_references": group_tests[name]}
                       for name, n in sorted(group_routines.items())},
        "scope": "index-reference candidates and legacy inventory; not instruction semantic or execution coverage",
    }
    # Retain the original reference-gap count as a historical/provenance axis.
    # Supplemental sources are separately identified rather than counted as C claims.
    supplemental = {int(row["pc"], 16): row for row in rows("maps/source_fidelity/reference_gap_mapping.csv")}
    alternate = rows("maps/source_fidelity/alternate_instruction_mapping.csv")
    assert set(supplemental) == set(by_pc) - set(mapped)
    summary["rooted_address_accounting"] = len(set(mapped) | set(supplemental))
    summary["rooted_unaccounted_after_supplement"] = len(set(by_pc) - set(mapped) - set(supplemental))
    summary["alternate_address_accounting"] = len(alternate)
    summary["total_decoded_address_accounting"] = summary["rooted_address_accounting"] + len(alternate)
    args.out.mkdir(parents=True, exist_ok=True)
    (args.out / "summary.json").write_text(json.dumps(summary, indent=2, sort_keys=True) + "\n")
    fields = ["pc", "bytes_hex", "mnemonic", "operand", "reference_status", "candidate_routines"]
    data = [{"pc": row["pc"], "bytes_hex": row["bytes_hex"], "mnemonic": row["mnemonic"],
             "operand": row["operand"], "reference_status": "referenced" if pc in mapped else "review_gap",
             "candidate_routines": ";".join(sorted(mapped.get(pc, ())))}
            for pc, row in sorted(by_pc.items())]
    write_csv(args.out / "instruction_reference_coverage.csv", fields, data)
    write_csv(args.out / "unreferenced_instruction_starts.csv", fields,
              [row for row in data if row["reference_status"] == "review_gap"])
    unified = []
    for pc, row in sorted(by_pc.items()):
        candidate = supplemental.get(pc)
        unified.append({"pc": row["pc"], "bytes_hex": row["bytes_hex"],
                        "kind": "rooted", "representation": "explicit_supplement" if candidate else "index_reference",
                        "context": candidate["existing_c"] if candidate else ";".join(sorted(mapped[pc])),
                        "pseudo": candidate["pseudo"] if candidate else ""})
    for row in alternate:
        unified.append({"pc": row["pc"], "bytes_hex": row["bytes_hex"],
                        "kind": "alternate_candidate", "representation": "explicit_supplement",
                        "context": row["context"], "pseudo": row["pseudo"]})
    write_csv(args.out / "unified_address_accounting.csv",
              ["pc", "bytes_hex", "kind", "representation", "context", "pseudo"],
              sorted(unified, key=lambda row: int(row["pc"], 16)))
    print(json.dumps(summary, indent=2, sort_keys=True))


if __name__ == "__main__":
    main()
