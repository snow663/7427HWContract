"""Load the two source inventories, verify admissions and decode stock bytes."""
from __future__ import annotations

import csv
import hashlib
import json
from pathlib import Path
import re
import sys
from collections import defaultdict

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
SEM = ROOT / "Semantically structured pseudo-source"
MAP = ROOT / "maps/structure"
for directory in (ROOT / "tools", ROOT / "tools/source_fidelity", SEM / "tools"):
    sys.path.insert(0, str(directory))

from admission import blob_id, require, validate_admissions
from check import catalog, validate, LEDGER
from check_anchors import check_module
from build_stock_assembly import consolidated_source, recorded_rom, EVIDENCE, EXPECTED_SHA256
from factory_rom_decode import decode, successors


def rows(path):
    with path.open(encoding="utf-8", newline="") as f:
        data = list(csv.DictReader(f))
    require(data and all(None not in r and None not in r.values() for r in data),
            f"Empty or malformed CSV {path}")
    return data


def table(stem):
    return rows(MAP / f"factory_{stem}.csv")


def keyed(records, column):
    result = {}
    for r in records:
        key = r[column]
        require(key and key not in result, f"Missing or duplicate {column} {key}")
        result[key] = r
    return result


def load_sources():
    modules = rows(SEM / "module_index.csv")
    reviews = json.loads((SEM / "audit/admission_reviews.json").read_text())
    universe = catalog(ROOT)
    validated = validate(ROOT, universe, json.loads((ROOT / LEDGER).read_text()))
    validate_admissions(ROOT, SEM, modules, reviews, universe, validated)
    modules = keyed(modules, "module_id")
    paths = {r["path"]: mid for mid, r in modules.items()}
    actual = {p.relative_to(SEM).as_posix() for p in (SEM / "modules").rglob("*.pseudo.c")}
    require(len(paths) == len(modules) and set(paths) == actual, "Unindexed semantic module")
    return modules, paths, keyed(reviews["reviews"], "module_id"), validated


def legacy_index(paths, modules):
    original = keyed(rows(ROOT / "pseudo-source/routine_index.csv"), "routine")
    migrated = keyed(rows(SEM / "audit/legacy_routine_migration.csv"), "routine")
    require(original.keys() == migrated.keys(), "Legacy routine migration inventory drift")
    actual = {p.relative_to(ROOT).as_posix() for p in (ROOT / "pseudo-source/src").rglob("*.c")}
    require({r["legacy_file"] for r in migrated.values()} == actual, "Legacy file inventory drift")
    contexts = defaultdict(set)
    for mid, module in modules.items():
        for path in module["legacy_context"].split(";"):
            contexts[path.strip()].add(mid)
    index = {}
    comments = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:[^"\\]|\\.)*"', re.S)
    for name, r in sorted(migrated.items()):
        path = r["legacy_file"]
        require(path == "pseudo-source/" + original[name]["file"], "Legacy path drift " + name)
        mid = paths[r["new_module"]] if r["new_module"] else None
        require(r["migration_status"] == (modules[mid]["status"] if mid else "pending_review"),
                "Migration status mismatch " + name)
        text = comments.sub(" ", (ROOT / path).read_text(encoding="utf-8"))
        signature = re.findall(r"^\s*([\w\s*]+?\b" + re.escape(name) + r"\s*\([^;{}]*\))\s*\{",
                               text, re.M)
        require(len(signature) == 1, "Cannot identify C declaration " + name)
        mentions = set(re.findall(r"\b(pcm_\w+)\s*\(", text)) & original.keys()
        index[name] = dict(source=path, blob=blob_id(ROOT / path), subsystem=r["subsystem"],
                           signature=" ".join(signature[0].split()), status=r["migration_status"],
                           primary=mid, context=sorted(contexts[path]),
                           lexical_calls=sorted(mentions - {name}))
    host = json.loads((HERE / "host_interfaces.json").read_text())
    require(set(host) == {key for key, row in index.items() if row["primary"] is None},
            "Review host-only contracts after a migration change")
    for name, interface in host.items():
        require(index[name]["blob"] == interface["blob"], "Stale host contract " + name)
        index[name]["host_contract"] = interface
    return index


def load_program(modules, paths, reviews):
    rom = recorded_rom(json.loads(EVIDENCE.read_text()))
    raw = b"\xff" * 0x4000 + rom.read(0x4000, 0xc000)
    require(hashlib.sha256(raw).hexdigest() == EXPECTED_SHA256, "Stock BMHM identity changed")
    assembly, _, _ = consolidated_source(rom)
    require(assembly == (ROOT / "source/stock_assembly/bmhm-stock.s").read_text(),
            "Stock assembly and instruction inventory disagree")
    code, streams, owner = {}, {}, {}
    for kind, stem in (("instruction", "instructions"), ("alternate", "alternate_entries")):
        for r in table("global_" + stem):
            pc = r["pc"]
            ins = decode(rom.read, int(pc, 16))
            require(pc not in code and ins.data == bytes.fromhex(r["bytes_hex"])
                    and ins.op == r["mnemonic"] and ins.operand == r["operand"],
                    f"Invalid {kind} decode at {pc}")
            code[pc], streams[pc] = ins, kind
    checked = set()
    for mid, review in reviews.items():
        text = (SEM / modules[mid]["path"]).read_text(encoding="utf-8")
        check_module(text, review["targets"], raw, checked)
        for target in review["targets"]:
            kind, pc = target.split(":", 1)
            if kind in ("instruction", "alternate"):
                require(pc not in owner and streams[pc] == kind, "Invalid owner at " + pc)
                owner[pc] = mid
    require(owner.keys() == code.keys(), "Coverage differs from the stock decode")
    for mid, module in modules.items():
        require(owner[module["entry"]] == mid, f"Primary entry {mid} in another module")
    migrated = keyed(rows(SEM / "audit/resident_entry_migration.csv"), "entry")
    require(migrated.keys() == keyed(rows(ROOT / "maps/audit/factory_function_inventory.csv"),
                                    "entry").keys(), "Resident inventory drift")
    for pc, r in migrated.items():
        require(owner[pc] == paths[r["new_module"]], f"Resident owner mismatch at {pc}")
    return rom, code, streams, owner, migrated


def control(rom, code, streams):
    """Regenerate successor triples and compare both endpoints and kinds."""
    slots = keyed(table("scheduler_slots"), "entry")
    vectors = keyed(table("global_vectors"), "vector_address")
    require({int(p, 16) for p in vectors} == set(range(0xffd6, 0x10000, 2)), "Vector coverage")
    require({int(r["slot_hex"], 16) for r in slots.values()} == set(range(16)), "Slot coverage")
    for row in vectors.values():
        require(rom.word(int(row["vector_address"], 16)) == int(row["target"], 16),
                "Stale vector " + row["name"])
    for entry, row in slots.items():
        address = 0x7a85 + 2 * int(row["slot_hex"], 16)
        require(int(row["table_word_address"], 16) == address and
                rom.word(address) == int(entry, 16), "Stale slot " + entry)
    frontiers = keyed(table("global_frontiers"), "pc")
    triples = set()
    for pc, i in code.items():
        for target, kind in successors(i):
            triples.add((pc, f"{target:04X}", kind))
        if i.op in {"WAI", "STOP"}:
            triples.add((pc, f"{i.next_pc:04X}", "conditional_resume_after_interrupt_or_wake"))
        if i.op == "SWI":
            triples.add((pc, vectors["FFF6"]["target"], "software_interrupt"))
        if i.op in {"JSR", "BSR"}:
            if i.target is not None:
                triples.add((pc, f"{i.target:04X}", "call"))
            elif pc == "7A4F":
                triples.update((pc, entry, "reviewed16_word_dispatch") for entry in slots)
            else:
                require(pc == "FAA5" and frontiers[pc]["target"] == "wordRAM[038E]",
                        "Unknown indirect call " + pc)
                triples.add((pc, frontiers[pc]["target"], "callback"))
    rooted = {e for e in triples if streams[e[0]] == "instruction" and e[2] != "callback"}
    recorded = [(r["pc"], r["target"], r["kind"]) for r in table("global_control_edges")]
    require(rooted == set(recorded) and len(recorded) == len(rooted), "Stock control edge mismatch")
    require({(p, t) for p, t, k in triples if t not in code} ==
            {(p, r["target"]) for p, r in frontiers.items()}, "Unclassified external edge")
    return sorted(triples), slots, vectors, frontiers
