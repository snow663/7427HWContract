#!/usr/bin/env python3
"""Query and verify the BMHM semantic graph. All commands are analysis only."""
from __future__ import annotations

import argparse
import json
from pathlib import Path
import re
import sys

from evidence import HERE, require
from impact import analyze, reachable
from model import Graph
from publish import export, publish, resource_indexes


def read_json(path):
    def unique(pairs):
        obj = dict(pairs)
        require(len(pairs) == len(obj), "Duplicate JSON property")
        return obj

    return json.loads(path.read_text(encoding="utf-8"), object_pairs_hook=unique)


def schema_checks(g):
    from jsonschema import Draft202012Validator
    sets = {"node": g.nodes, "edge": g.edges, "legacy": g.legacy}
    for name, data in sets.items():
        schema = read_json(HERE / "schemas" / (name + ".schema.json"))
        Draft202012Validator.check_schema(schema)
        validator = Draft202012Validator(schema)
        for key, value in data.items():
            for error in validator.iter_errors(value):
                raise ValueError(f"{name} {key} at {error.json_path}: {error.message}")
    schema = read_json(HERE / "schemas/resource.schema.json")
    Draft202012Validator.check_schema(schema)
    validator = Draft202012Validator(schema)
    catalogs = resource_indexes(g)
    for group in ("ram", "hardware", "calibration", "rom"):
        for addr, value in catalogs[group].items():
            for error in validator.iter_errors(value):
                raise ValueError(f"Resource {addr} at {error.json_path}: {error.message}")


def validate(g):
    rooted = {p for p, stream in g.stream.items() if stream == "instruction"}
    require(reachable(g, set()) == rooted, "Vector-rooted reachability differs from stock")
    for key, e in g.edges.items():
        if e["kind"] != "vector":
            require(g.owner[e["pc"]] == e["source"] and key in g.nodes[e["source"]]["outgoing"],
                    "Wrong source " + key)
        if e["target"] in g.owner:
            require(g.owner[e["target"]] == e["destination"]
                    and key in g.nodes[e["destination"]]["incoming"], "Wrong destination " + key)
        else:
            require(e["pc"] in g.frontiers and "boundary" in e, "Missing boundary " + key)
    for mid, node in g.nodes.items():
        require(set(node["inputs"] + node["outputs"]) == node["accesses"].keys(),
                "Missing access " + mid)
        require(set(node["entry_points"]) <= set(node["starts"]), "Invalid entry " + mid)
        for p in node["starts"]:
            for guard in g.guards.get(p, []):
                require(guard.split(".")[0] in node["branches"], "Unbound guard " + p)


def show(g, query):
    legacy = g.legacy.get(query)
    if legacy and legacy["primary"] is None:
        return {"symbol": query, "legacy": legacy, "node": None}
    n = g.nodes[g.find(query)]
    detail = {"node": n, "edges": {k: g.edges[k] for k in n["incoming"] + n["outgoing"]},
              "order": {k: g.order[k] for k in n["order_witnesses"]}}
    if legacy:
        detail["legacy"] = legacy
    return detail


def profile(path):
    data = read_json(path)
    require(set(data) == {"mode", "remove"} and data["mode"] == "analysis_only",
            "Expected mode=analysis_only and remove")
    values = data["remove"]
    require(isinstance(values, list) and all(isinstance(v, str) for v in values)
            and len(set(values)) == len(values), "Invalid removal list")
    return values


def run(args):
    g = Graph()
    validate(g)
    if args.command in {"build", "check"}:
        if args.schemas:
            schema_checks(g)
        count = publish(g, check=args.command == "check")
        print(f"{args.command}: {count} graph files, {len(g.nodes)} modules, {len(g.legacy)} C symbols, "
              f"{len(g.code)} starts, {len(g.sites)} memory sites, {len(g.frontiers)} external sites")
        return 0
    if args.command == "export":
        export(g, args.directory)
        print("Exported graph and full JSONL indexes to", args.directory)
        return 0
    if args.command == "show":
        result = show(g, args.identifier)
    elif args.command == "byte":
        address = args.address.upper().removeprefix("$").removeprefix("0X")
        require(re.fullmatch("[0-9A-F]{1,4}", address), "Expected hexadecimal CPU address")
        address = address.zfill(4)
        require(address in g.resources, "No finite byte reference found. Symbolic effects may still apply.")
        result = g.byte(address)
    elif args.command == "impact":
        require(bool(args.ids) != bool(args.profile), "Specify module IDs or a profile")
        result = analyze(g, profile(args.profile) if args.profile else args.ids,
                         read_json(args.review) if args.review else None)
        if args.summary:
            result = {k: v for k, v in result.items() if k not in {"obligations", "decisions"}}
    else:
        result = g.summary
    print(json.dumps(result, ensure_ascii=False, indent=2))
    return 2 if args.command == "impact" and result["unresolved"] else 0


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    for action in ("check", "build"):
        cmd = commands.add_parser(action, help="Compare or regenerate the checked-in snapshot")
        cmd.add_argument("--schemas", action="store_true", help="Also check JSON Schema (needs jsonschema)")
    commands.add_parser("summary")
    commands.add_parser("show").add_argument("identifier", help="Module ID, instruction PC or C symbol")
    commands.add_parser("byte").add_argument("address", help="Logical hex CPU address including word overlaps")
    commands.add_parser("export").add_argument("directory", type=Path)
    impact = commands.add_parser("impact", help="Account for a hypothetical omission. Exit 2 if unresolved.")
    impact.add_argument("ids", nargs="*", help="Exact module IDs or group.subsystem")
    impact.add_argument("--profile", type=Path)
    impact.add_argument("--review", type=Path)
    impact.add_argument("--summary", action="store_true")
    try:
        return run(parser.parse_args())
    except (ValueError, KeyError, OSError, ImportError, TypeError) as exc:
        print(f"Graph rejected: {exc}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
