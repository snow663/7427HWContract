"""Counterfactual removal accounting. No edits to executable firmware."""
from collections import Counter, defaultdict
import hashlib
import json

from evidence import require
from memory import expand, mask_at


def select(g, tokens):
    selected = set()
    for token in tokens:
        if token.startswith("group."):
            group = token[6:]
            require(group in g.summary["groups"], "Unknown subsystem " + group)
            selected.update(k for k, n in g.nodes.items() if n["subsystem"] == group)
        else:
            # No silent widening from an interior PC or a legacy symbol to a
            # possibly shared semantic module. 'show' resolves those first.
            require(token in g.nodes, "Use a module ID or group.<name>. Resolve via show first: " + token)
            selected.add(token)
    require(selected, "Empty removal selection")
    return selected


def reachable(g, removed):
    """Vector-rooted control paths, ignoring unknown callback effects."""
    next_pc = defaultdict(list)
    for pc, target, kind in g.arcs:
        if target in g.code and g.stream[pc] == "instruction":
            next_pc[pc].append(target)
    pending = [edge["target"] for edge in g.edges.values() if edge["kind"] == "vector"]
    seen = set()
    while pending:
        pc = pending.pop()
        if pc in seen or g.owner[pc] in removed:
            continue
        seen.add(pc)
        pending.extend(next_pc[pc])
    return seen


def obligation_set(g, removed):
    items = {}

    def add(kind, key, **data):
        identity = kind + "." + key
        require(identity not in items, "Duplicate obligation " + identity)
        items[identity] = {"kind": kind, **data}

    for key, edge in g.edges.items():
        src, dst = edge["source"], edge["destination"]
        if (src in removed) != (dst in removed):
            # Includes live caller obligations, removed call side effects,
            # fall-through, vectors, normal continuations and external hooks.
            add("incoming" if dst in removed else "outgoing", key, edge=edge)
    for key, witness in g.order.items():
        if removed.intersection(witness["ordered_modules"]):
            add("ordering", key, witness=witness)
    for mid in sorted(removed):
        node = g.nodes[mid]
        add("machine", mid, module=mid, legacy=node["legacy"], state=node["machine"],
            review=node["open_scope"], contracts=sorted(node["procedure_contracts"]))
        for pc, site in node["accesses"].items():
            if site["binding"] not in {"absolute", "finite_context_union",
                                       "reviewed_conditional_footprint"}:
                add("symbolic", pc, module=mid, pc=pc, site=site)
            special = set(site["windows"]) - {"ram", "calibration_or_header", "resident_rom"}
            if special:
                add("device_or_external", pc, module=mid, pc=pc, site=site)
            if "W" in site["access"]:
                # Even a write without a known software reader needs a disposition.
                add("write", pc, module=mid, pc=pc, site=site)

    touched = {a for m in removed for s in g.nodes[m]["accesses"].values() for a in expand(s)}
    for addr in sorted(touched):
        res = g.resources[addr]
        for w in res["writers"]:
            change = mask_at(g.sites[w], addr, "write")
            if not change:
                continue
            for r in res["readers"]:
                if (g.owner[w] in removed) == (g.owner[r] in removed):
                    continue
                overlap = change & mask_at(g.sites[r], addr, "read")
                if not overlap:
                    continue
                others = {p: f"{m:02X}" for p in res["writers"]
                          if g.owner[p] not in removed and p != w
                          and (m := mask_at(g.sites[p], addr, "write") & overlap)}
                add("lost_writer" if g.owner[w] in removed else "lost_reader",
                    f"{addr}.{w}.{r}", address=addr, overlap=f"{overlap:02X}",
                    writer=w, producer=g.owner[w], reader=r, consumer=g.owner[r],
                    write_role=g.sites[w].get("effect", "possible_new_value"),
                    read_role=("refresh" if g.sites[r].get("role", "").startswith("interrupt-masked self-copy")
                               else "preservation" if g.sites[r]["op"] in {"BSET", "BCLR"}
                               else "value_or_test"),
                    other_retained_writer_candidates=others)
    # A pointer bound by a surviving call can depend on a removed writer
    # even when the generic helper has no address of its own.
    for addr, res in g.resources.items():
        for bound in res.get("via_call", []):
            if (addr in touched or bound["caller"] in removed or bound["helper"] in removed or
                    g.owner[bound["target"]] in removed):
                key = ".".join([addr, bound["context"], bound["call"], bound["access_pc"]])
                add("bound_address", key, address=addr, binding=bound,
                    readers=res["readers"], writers=res["writers"])
    # Compare actual starts, including surviving entry points inside a module.
    lost = defaultdict(list)
    for pc in sorted(reachable(g, set()) - reachable(g, removed)):
        if g.owner[pc] not in removed:
            lost[g.owner[pc]].append(pc)
    for mid, pcs in lost.items():
        add("lost_reachability", mid, module=mid, starts=pcs)
    return dict(sorted(items.items()))


def analyze(g, tokens, review=None):
    removed = select(g, tokens)
    items = obligation_set(g, removed)
    # A decision for one cut cannot be silently reused for a different cut,
    # source revision, reader, bit mask or gate.
    digest = hashlib.sha256()
    for record in (g.summary, g.nodes, g.edges, g.order, g.legacy, sorted(removed), items):
        digest.update(json.dumps(record, sort_keys=True, separators=(",", ":")).encode())
    fingerprint = digest.hexdigest()
    records = {}
    if review is not None:
        require(set(review) == {"fingerprint", "decisions"} and review["fingerprint"] == fingerprint,
                "Review is stale or for a different selection")
        require(isinstance(review["decisions"], list), "Decisions must be a list")
        for r in review["decisions"]:
            require(set(r) == {"id", "decision", "reason", "evidence"}, "Invalid decision fields")
            key = r["id"]
            require(key in items and key not in records, "Unknown or duplicate obligation " + key)
            require(r["decision"] in {"remove", "retain", "reassign", "constant", "simplify", "cleanup"},
                    "Bad disposition " + key)
            require(all(isinstance(r[k], str) and r[k].strip() for k in ("reason", "evidence")),
                    "Missing decision evidence " + key)
            records[key] = r

    return {
        "mode": "analysis_only", "build_authorized": False,
        "removed": sorted(removed), "fingerprint": fingerprint,
        "counts": dict(sorted(Counter(v["kind"] for v in items.values()).items())),
        "unresolved": len(items) - len(records), "decisions": records,
        "retained_opaque_sites": sorted(p for p in g.frontiers if g.owner[p] not in removed),
        "retained_runtime_pointers": sorted(p for p, s in g.sites.items()
                                          if g.owner[p] not in removed and s["binding"] == "runtime_pointer"),
        "obligations": items,
    }
