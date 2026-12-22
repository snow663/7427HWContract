"""Connect the reviewed BMHM modules without treating file boundaries as calls."""
from __future__ import annotations

from collections import Counter, defaultdict
from pathlib import Path

from evidence import (EXPECTED_SHA256, SEM, control, keyed, legacy_index, load_program,
                      load_sources, require, table)
from machine import effects, local_analysis
from memory import bind_arguments, index_memory, mask_at


def collect(records, column):
    groups = defaultdict(list)
    for r in records:
        groups[r[column]].append(r)
    return groups


def link(code, owners, streams, arcs, slots, vectors, frontiers):
    schedules = {(r["call_pc"], r["target"]): r for r in table("scheduler_calls")}
    hooks = keyed(table("external_hook_contracts"), "call_pc")
    clears = keyed(table("indexed_clear_calls"), "call_pc")
    bindings = collect(table("global_call_bindings"), "call_pc")
    edges = {}
    for pc, target, kind in arcs:
        src, dst = owners[pc], owners.get(target)
        if src == dst and kind not in {"call", "reviewed16_word_dispatch", "software_interrupt"}:
            continue
        key = f"{pc}.{kind}.{target}"
        edge = dict(source=src, pc=pc, kind=kind, target=target,
                    destination=dst or "external." + pc, stream=streams[pc])
        if dst is None:
            edge["boundary"] = frontiers[pc]["boundary"]
            if pc in hooks:
                hook = hooks.pop(pc)
                require(hook["destination"] == target and bytes.fromhex(hook["bytes_hex"]) == code[pc].data,
                        "Stale external target " + pc)
                edge["hook"] = hook
        if kind in {"call", "reviewed16_word_dispatch", "callback"}:
            edge["continuation_if_return"] = f"{code[pc].next_pc:04X}"
            if pc in bindings:
                edge["arguments"] = {r["entry"]: {reg: r["argument_" + reg] for reg in "XYD"}
                                     for r in bindings[pc]}
            if pc in clears:
                clear = clears.pop(pc)
                require(clear["helper"] == target, "Clear target drift " + pc)
                edge["initialize"] = clear
            if kind == "reviewed16_word_dispatch":
                row = slots[target]
                edge.update(slot=row["slot_hex"], table_word=row["table_word_address"])
        sched = schedules.pop((pc, "" if kind == "callback" else target), None)
        if sched:
            require(bytes.fromhex(sched["bytes_hex"]) == code[pc].data, "Scheduler mismatch " + pc)
            edge["schedule"] = {k: sched[k] for k in ("scope", "guard", "nominal_period_ticks", "rate_limit")}
        edges[key] = edge
    require(not hooks and not schedules and not clears, "Missing call, initialization or scheduler joins")
    for vector, r in vectors.items():
        target = r["target"]
        edges["vector." + vector] = dict(source="vector." + vector, pc=vector, kind="vector",
                                        name=r["name"], target=target, destination=owners[target],
                                        stream="vector")
    return edges


def procedure_contracts(owners, entries):
    result = defaultdict(dict)
    deltas = {}
    for stem, name in (("stack_contracts", "stack"), ("interrupt_mask_contracts", "mask"),
                       ("execution_cycle_envelopes", "nominal_cycles")):
        by_entry = keyed(table(stem), "entry")
        # Resident migration and procedure inventory use different roots.
        deltas[name] = dict(no_entry_contract=sorted(entries.keys() - by_entry.keys()),
                            additional_roots=sorted(by_entry.keys() - entries.keys()))
        for pc, item in by_entry.items():
            result[owners[pc]].setdefault(pc, {})[name] = item
    return result, deltas


class Graph:
    def __init__(self):
        modules, paths, reviews, formal = load_sources()
        self.legacy = legacy_index(paths, modules)
        rom, self.code, self.stream, self.owner, resident = load_program(modules, paths, reviews)
        arcs, slots, vectors, self.frontiers = control(rom, self.code, self.stream)
        self.arcs = arcs
        self.edges = link(self.code, self.owner, self.stream, arcs, slots, vectors, self.frontiers)
        self.sites, self.resources = index_memory(self.code, self.stream)
        generic_bytes = len(self.resources)
        bind_arguments(self.edges, self.sites, self.owner, self.resources)
        self.resources = dict(sorted(self.resources.items()))
        contracts, deltas = procedure_contracts(self.owner, resident)
        self.order = keyed(table("joined_state_transitions"), "id")
        witnesses = defaultdict(list)
        for name, witness in self.order.items():
            ids = [self.owner[pc] for pc in witness["ordered_PC_anchors"].split(";")]
            witness["ordered_modules"] = ids
            for mid in set(ids):
                witnesses[mid].append(name)

        owned, local = defaultdict(dict), defaultdict(list)
        for pc, ins in sorted(self.code.items()):
            owned[self.owner[pc]][pc] = ins
        for pc, target, kind in arcs:
            local[self.owner[pc]].append((pc, target, kind))
        incoming = collect_keys(self.edges, "destination")
        outgoing = collect_keys(self.edges, "source")
        mapped = collect_keys(self.legacy, "primary")
        self.nodes = {}
        self.guards = {}
        for mid, m in sorted(modules.items()):
            code = owned[mid]
            origins = {self.stream[pc] for pc in code}
            require(len(origins) == 1, "Mixed rooted and alternate node " + mid)
            entries = {m["entry"]} | (code.keys() & resident.keys()) | contracts[mid].keys()
            entries.update(self.edges[e]["target"] for e in incoming[mid])
            if "alternate" in origins:
                destinations = {t for _, t, _ in local[mid]}
                entries.update(code.keys() - destinations)
            state, branches, guards = local_analysis(code, entries, local[mid])
            self.guards.update(guards)
            for e in outgoing[mid]:
                edge = self.edges[e]
                edge["requires"] = guards.get(edge["pc"], [])
            accesses = {p: self.sites[p] for p in code if p in self.sites}
            for p, site in accesses.items():
                if p in guards:
                    site["requires"] = guards[p]
            self.nodes[mid] = {
                "id": mid, "name": Path(m["path"]).name.removesuffix(".pseudo.c"),
                "subsystem": m["path"].split("/")[1],
                "source": f"{SEM.name}/{m['path']}", "source_blob": reviews[mid]["module_blob"],
                "status": m["status"], "scope": m["scope"], "open_scope": m["open_scope"],
                "legacy": mapped[mid], "stream": next(iter(origins)),
                "starts": list(code), "size_bytes": sum(len(i.data) for i in code.values()),
                "entry": m["entry"], "entry_points": sorted(entries),
                "resident_entries": sorted(code.keys() & resident.keys()),
                "incoming": incoming[mid], "outgoing": outgoing[mid],
                "branches": branches, "machine": state,
                "inputs": [pc for pc, s in accesses.items() if "R" in s["access"]],
                "outputs": [pc for pc, s in accesses.items() if "W" in s["access"]],
                "accesses": accesses, "order_witnesses": sorted(witnesses[mid]),
                "procedure_contracts": contracts[mid],
            }
        for edge in self.edges.values():
            if edge["destination"] in self.nodes:
                destination = self.nodes[edge["destination"]]
                edge["target_local_reads"] = destination["machine"]["local_live_in"][edge["target"]]
        self.summary = {
            "schema": 1, "rom_sha256": EXPECTED_SHA256, "modules": len(self.nodes),
            "groups": dict(sorted(Counter(m["subsystem"] for m in self.nodes.values()).items())),
            "modules_without_primary_legacy_symbol": sum(not n["legacy"] for n in self.nodes.values()),
            "instruction_bytes": sum(n["size_bytes"] for n in self.nodes.values()),
            "review_status": dict(Counter(m["status"] for m in self.nodes.values())),
            "formal_review_units": len(formal), "legacy": len(self.legacy),
            "legacy_pending": sorted(k for k, r in self.legacy.items() if not r["primary"]),
            "procedure_root_differences": deltas,
            "resident_entries": len(resident), "instruction_starts": dict(Counter(self.stream.values())),
            "control_edges": sum(self.stream[p] == "instruction" and k != "callback" for p, t, k in arcs),
            "indexed_links": dict(sorted(Counter(e["kind"] for e in self.edges.values()).items())),
            "order_witnesses": len(self.order), "external_sites": len(self.frontiers),
            "access_sites": len(self.sites),
            "address_bindings": dict(sorted(Counter(s["binding"] for s in self.sites.values()).items())),
            "explicit_bytes_below_4000": sum(a < "4000" for a in self.resources),
            "generic_bytes_including_checksum": generic_bytes,
            "bound_accesses": sum(len(s.get("bound", [])) for s in self.sites.values()),
            "qualified_bytes_including_checksum": len(self.resources),
            "scope": "Stock structural dependency evidence only. No firmware build authorization.",
        }

    def find(self, value):
        if value in self.legacy:
            mid = self.legacy[value]["primary"]
            if not mid:
                raise ValueError(value + " has no admitted primary module")
            return mid
        pc = value.upper().removeprefix("$").removeprefix("0X")
        if pc in self.owner:
            return self.owner[pc]
        raise ValueError("Unknown routine or instruction start " + value)

    def byte(self, addr):
        r = self.resources[addr]
        view = {"address": addr, **r}
        for side, mode in (("readers", "read"), ("writers", "write")):
            view[side] = [
                dict(pc=pc, node=self.owner[pc], op=self.sites[pc]["op"],
                     mask=f"{mask_at(self.sites[pc], addr, mode):02X}",
                     binding=self.sites[pc]["binding"], requires=self.guards.get(pc, []),
                     effect=self.sites[pc].get("effect"))
                for pc in r[side]]
        return view

    def instructions(self):
        for pc, ins in sorted(self.code.items()):
            reads, writes = effects(ins)
            yield dict(pc=pc, owner=self.owner[pc], stream=self.stream[pc], op=ins.op,
                       operand=ins.operand, encoding=ins.data.hex().upper(),
                       cpu_reads=sorted(reads), cpu_writes=sorted(writes),
                       requires=self.guards.get(pc, []), memory_site=pc if pc in self.sites else None)


def collect_keys(mapping, column):
    result = defaultdict(list)
    for key, row in sorted(mapping.items()):
        result[row[column]].append(key)
    return result
