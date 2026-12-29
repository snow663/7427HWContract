"""Byte overlap indexes. All addresses are CPU addresses, never file padding."""
from collections import defaultdict
from evidence import keyed, require, table


def window(addr):
    """Logical windows only. INIT is the one pre-relocation register write."""
    n = int(addr, 16)
    if n < 0x0400:
        return "ram"
    if n == 0x103D:
        return "init_before_relocation"
    if 0x0E00 <= n < 0x1000:
        return "conditional_eeprom"
    if n < 0x2000:
        return "external_select"
    if n < 0x3000:
        return "program_select"
    if n < 0x3060:
        return "cpu_register"
    if n < 0x3800:
        return "io1"
    if n < 0x4000:
        return "io2"
    if n < 0x7100:
        return "calibration_or_header"
    return "resident_rom"


def compact(addresses):
    """Keep small footprints explicit, compress long regular checksum strides."""
    if len(addresses) < 64:
        return {"bytes": addresses}
    values = [int(a, 16) for a in addresses]
    step = values[1] - values[0]
    if step > 0 and values == list(range(values[0], values[-1] + 1, step)):
        return {"stride": {"first": addresses[0], "step": step, "count": len(values)}}
    return {"bytes": addresses}


def expand(site):
    if "stride" in site:
        s = site["stride"]
        start = int(s["first"], 16)
        return [f"{start + i*s['step']:04X}" for i in range(s["count"])]
    return site["bytes"]


def classify(pc, ins, alias, stream):
    a = ins.access()
    site = dict(op=ins.op, operand=ins.operand, access=a["access"], width=a["width_bits"])
    if a["address"] is not None:
        addresses = [f"{(a['address'] + offset) & 0xffff:04X}" for offset in range(a["width_bits"] // 8)]
        site["binding"] = "absolute"
    elif stream == "alternate":
        require(ins.mode == "indexed_x" and "F564" <= pc <= "F5A1", "New alternate binding " + pc)
        addresses = []
        site.update(binding="alternate_frame", expression=f"X+{a['offset']}", condition="F564 stack frame")
    else:
        require(alias and alias["access"] == a["access"] and int(alias["width_bits"]) == a["width_bits"]
                and bytes.fromhex(alias["bytes_hex"]) == ins.data, "Alias mismatch at " + pc)
        addresses = alias["conditional_target_bytes"].split(";") if alias["conditional_target_bytes"] else []
        site.update(binding=alias["contract_class"], expression=alias["address_expression"],
                    condition=alias["condition"], role=alias["role"])
    site.update(compact(addresses))
    require(expand(site) == addresses, "Footprint encoding drift " + pc)
    site["windows"] = sorted({window(addr) for addr in addresses})
    # A write mask denotes possible new data. The actual bus operation is full-width.
    if "R" in a["access"]:
        used = 0xff
        if ins.op in {"BRSET", "BRCLR"}:
            used = ins.mask
        if ins.op in {"BSET", "BCLR"}:
            used = 0xff ^ ins.mask
        site["read_mask"] = f"{used:02X}"
    if "W" in a["access"]:
        site["write_mask"] = f"{ins.mask if ins.mask is not None else 255:02X}"
        if ins.op == "CLR":
            site["bus_review"] = "value write only in ownership map, preserve machine read side effects"
    return site


def index_memory(code, streams):
    aliases = keyed(table("global_alias_sites"), "pc")
    expected = {p for p, i in code.items() if streams[p] == "instruction" and i.access()
                and i.access()["address"] is None}
    require(aliases.keys() == expected, "Indexed address contracts do not cover the rooted sites")
    resources = defaultdict(lambda: {"readers": [], "writers": []})
    sites = {}
    for pc, ins in sorted(code.items()):
        if ins.access() is None:
            continue
        site = sites[pc] = classify(pc, ins, aliases.get(pc), streams[pc])
        for address in expand(site):
            for mode, key in (("R", "readers"), ("W", "writers")):
                if mode in site["access"]:
                    resources[address][key].append(pc)
    existing = keyed(table("global_alias_owners"), "byte_address")
    require({p for p in resources if p < "4000"} == existing.keys(), "Byte inventory drift")
    roles = keyed(table("global_state_ownership"), "byte_address")
    for addr, res in resources.items():
        res["window"] = window(addr)
        if addr in existing:
            for side in ("readers", "writers"):
                require(";".join(res[side]) == existing[addr][side], f"Wrong {side} at {addr}")
        if addr in roles and roles[addr]["named_roles_at_base"]:
            res["role_hint"] = roles[addr]["named_roles_at_base"]
    for r in table("global_flag_writers"):
        pc, addr = r["writer_pc"], r["byte_address"]
        require(pc in resources[addr]["writers"], "Flag site absent " + pc)
        if r["effect_on_bit"].startswith("preserve"):
            skip = sites[pc].setdefault("preserve", {})
            skip[addr] = f"{int(skip.get(addr, '00'), 16) | int(r['mask'], 16):02X}"
    for row in table("global_gate_lifetimes"):
        res = resources[row["byte_address"]]
        res.setdefault("gates", {})[row["mask"]] = row["gate"]
    # A refresh is still a write and still needs review on removal. Never let
    # it count as a producer of new bits just because a byte has a writer.
    for site in sites.values():
        if site.get("role") == "interrupt-masked self-copy; preserves stored bits":
            if site["access"] == "W":
                site.update(write_mask="00", effect="refresh_self_copy")
                site.pop("preserve", None)
        if site.get("role") == "RAM clear helper" and "W" in site["access"]:
            site["effect"] = "conditional_clear"
    return sites, dict(sorted(resources.items()))


def mask_at(site, address, direction):
    mask = int(site[direction + "_mask"], 16)
    if direction == "write":
        mask &= ~int(site.get("preserve", {}).get(address, "00"), 16)
    return mask


def bind_arguments(edges, sites, owners, resources):
    """Specialize only simple entry-register offsets with literal caller arguments.

    Keep the enclosing generic-entry site and each call's provenance. Do not
    flatten a caller's stack address or an unknown argument to ordinary RAM.
    """
    import re
    parameters = defaultdict(list)
    for row in table("global_alias_contexts"):
        if row["analysis_class"] == "caller_parameter":
            parameters[row["entry"]].append(row)
    for edge in edges.values():
        if edge["kind"] != "call":
            continue
        for param in parameters[edge["target"]]:
            pc, expr = param["pc"], param["analysis_expression"]
            match = re.fullmatch(r"entry_([XY])(?:\+(\d+))?", expr)
            if not match:
                continue
            reg, offset = match[1], int(match[2] or 0)
            site = sites[pc]
            for root, binding in edge.get("arguments", {}).items():
                for value in binding[reg].split(";"):
                    if not re.fullmatch(r"\$[0-9A-F]{4}", value):
                        continue
                    base = int(value[1:], 16) + offset
                    addresses = [f"{(base+i) & 65535:04X}" for i in range(site["width"] // 8)]
                    record = dict(call=edge["pc"], context=root, target=edge["target"],
                                  access_pc=pc, argument=value, expression=expr, bytes=addresses)
                    site.setdefault("bound", []).append(record)
                    for addr in addresses:
                        res = resources.setdefault(addr, dict(window=window(addr), readers=[], writers=[]))
                        res.setdefault("via_call", []).append(dict(caller=owners[edge["pc"]],
                              helper=owners[pc], **record))
