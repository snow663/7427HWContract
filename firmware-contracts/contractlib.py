"""Read-only consumer interface for the three versioned firmware contracts."""
from pathlib import Path
import hashlib
import json

ROOT = Path(__file__).resolve().parent

def address(value):
    """Addresses are integers or hexadecimal strings ($/0x prefixes optional)."""
    n = int(value.removeprefix("$"), 16) if isinstance(value, str) else value
    if not isinstance(n, int) or not 0 <= n <= 0xffff:
        raise ValueError("address must fit in 16 bits")
    return n

class Contracts:
    def __init__(self, root=ROOT, implementation="r6"):
        root = Path(root)
        if not implementation.isidentifier():
            raise ValueError("invalid implementation identifier")
        self.isa, self.hal, self.abi = [
            json.loads((root / file).read_text())
            for file in ("isa.json", "hal.json", f"abi/{implementation}.json")
        ]
        for data, schema in zip((self.isa, self.hal, self.abi),
                               ("7427.isa.v1", "7427.hal.v1", "7427.abi.v1")):
            if data["schema"] != schema:
                raise ValueError(f"unsupported schema {data['schema']}")

    def identify_rom(self, raw):
        ref = self.abi["reference"]
        return len(raw) == ref["size_bytes"] and hashlib.sha256(raw).hexdigest() == ref["sha256"]

    def opcode(self, encoding):
        """Encoding is bytes or a hex string, including any prebyte."""
        key = encoding.hex().upper() if isinstance(encoding, bytes) else encoding.upper()
        return self.isa["entries"].get(key)

    def region(self, addr):
        addr = address(addr)
        return next(r for r in self.hal["regions"]
                    if address(r["start"]) <= addr <= address(r["end"]))

    def register(self, addr):
        return self.hal["registers"].get(f"{address(addr):04X}")

    def routine(self, name):
        return self.abi["routines"][name]

    def accesses(self, addr):
        """Observed fixed operand sites only, not an exhaustive usage result."""
        return self.abi["hal_bindings"].get(f"{address(addr):04X}")

    def allocation(self, addr):
        """No automatic allocation/reuse grants in v1, including absent entries."""
        return {"address": f"{address(addr):04X}", "granted": False,
                "region": self.region(addr)["kind"],
                "reason": "requires independently verified ownership and hardware constraints"}
