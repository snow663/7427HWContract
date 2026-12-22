"""Deterministic, diffable graph snapshots and optional complete PC export."""
from __future__ import annotations

import json
from pathlib import Path

from evidence import HERE, require
from memory import expand


def compact(data):
    return json.dumps(data, ensure_ascii=False, separators=(",", ":"))


def mapping(d, indent=0):
    if not d:
        return "{}"
    pad = "  " * (indent + 1)
    return "{\n" + ",\n".join(pad + compact(k) + ": " + compact(v)
                               for k, v in d.items()) + "\n" + "  " * indent + "}"


def format_node(node):
    parts = []
    for k, v in node.items():
        value = mapping(v, 1) if isinstance(v, dict) else compact(v)
        parts.append("  " + compact(k) + ": " + value)
    return "{\n" + ",\n".join(parts) + "\n}"


def path_for(n):
    return f"nodes/{n['subsystem']}/{n['id']}.json"


def resource_indexes(g):
    """The checksum reads 49,144 ROM bytes. Store its eight strides once."""
    buckets = {"ram": {}, "hardware": {}, "calibration": {}, "rom": {}}
    sweep = {p: s["stride"] for p, s in g.sites.items() if s.get("role") == "ROM checksum block"}
    for addr, r in g.resources.items():
        row = dict(r)
        if addr >= "4000":
            row["readers"] = [p for p in r["readers"] if p not in sweep]
            if not row["readers"] and not r["writers"] and "via_call" not in r:
                continue
        k = ("ram" if addr < "0400" else "hardware" if addr < "4000"
             else "calibration" if addr < "7100" else "rom")
        buckets[k][addr] = row
    return {**buckets, "checksum": sweep}


def catalog_md(g):
    lines = ["# BMHM semantic module index", "",
             "Open an ID for its JSON definition or a name for the reviewed pseudo-C. "
             "Read and write counts refer to instruction sites. A read-modify-write contributes to both. "
             "An asterisk marks an alternate-only module.", "",
             "[Guide](README.md) · [Legacy symbols](indexes/legacy.json) · "
             "[Control edges](indexes/edges.json) · [Instruction owners](indexes/owners.json)", "",
             " · ".join(f"[{k.title()} ({v})](#{k})" for k, v in g.summary["groups"].items()), ""]
    for group in g.summary["groups"]:
        lines += ["## " + group.title(), "",
                  "| ID | Semantic module | Bytes | Reads | Writes | Legacy symbols |",
                  "|---|---|---:|---:|---:|---|"]
        for mid, n in g.nodes.items():
            if n["subsystem"] != group:
                continue
            source = "../" + n["source"].replace(" ", "%20")
            name = n["name"].split("_", 1)[-1].replace("_", " ")
            marker = " \\*" if n["stream"] == "alternate" else ""
            symbols = ", ".join(f"`{r}`" for r in n["legacy"]) or "—"
            lines.append(f"| [{mid}]({path_for(n)}){marker} | [{name}]({source}) | "
                         f"{n['size_bytes']} | {len(n['inputs'])} | {len(n['outputs'])} | {symbols} |")
        lines.append("")
    lines += ["## Pending legacy mappings", "",
              "The following host contracts have no admitted primary module.", ""]
    for name in g.summary["legacy_pending"]:
        lines.append(f"- [{name}](../{g.legacy[name]['source']})")
    return "\n".join(lines)


def snapshot(g):
    output = {path_for(n): format_node(n) for n in g.nodes.values()}
    idx = {mid: {"name": n["name"], "definition": path_for(n), "subsystem": n["subsystem"],
                 "entry": n["entry"], "stream": n["stream"], "status": n["status"]}
           for mid, n in g.nodes.items()}
    for stem, data in {"nodes": idx, "owners": dict(sorted(g.owner.items())),
                       "legacy": g.legacy, "edges": dict(sorted(g.edges.items())),
                       "order": g.order, **resource_indexes(g)}.items():
        output["indexes/" + stem + ".json"] = mapping(data)
    output["indexes/summary.json"] = json.dumps(g.summary, indent=2)
    output["INDEX.md"] = catalog_md(g)
    return {p: (s + "\n").encode("utf-8") for p, s in output.items()}


def publish(g, directory=HERE, check=False):
    files = snapshot(g)
    actual = {f.relative_to(directory).as_posix()
              for folder in ("indexes", "nodes") for f in (directory / folder).rglob("*.json")}
    require(not actual - files.keys(), "Orphaned files in snapshot " + str(sorted(actual - files.keys())))
    stale = []
    for path, data in files.items():
        if directory != HERE and path == "INDEX.md":
            continue  # Relative source links belong to the in-repository catalog.
        dest = directory / path
        if dest.is_file() and dest.read_bytes() == data:
            continue
        if check:
            stale.append(path)
        else:
            dest.parent.mkdir(exist_ok=True, parents=True)
            dest.write_bytes(data)
    require(not stale, f"{len(stale)} missing or stale files: {stale[:6]}")
    return len(files)


def export(g, directory):
    directory = Path(directory)
    require(directory.resolve() != HERE, "Choose a separate export directory")
    require(not directory.exists() or not any(directory.iterdir()), "Export directory must be empty")
    publish(g, directory)
    cases = {
        "instructions": g.instructions(),
        "flow": (dict(id=f"{p}.{k}.{t}", pc=p, target=t, kind=k, stream=g.stream[p],
                      source=g.owner[p], destination=g.owner.get(t, "external." + p))
                 for p, t, k in g.arcs),
        "resources": ({"address": addr, **r} for addr, r in g.resources.items()),
        "sites": (dict(pc=pc, owner=g.owner[pc], expanded_bytes=expand(s), **s)
                  for pc, s in g.sites.items()),
    }
    for name, records in cases.items():
        with (directory / (name + ".jsonl")).open("w", encoding="utf-8", newline="\n") as out:
            for row in records:
                out.write(compact(row) + "\n")
