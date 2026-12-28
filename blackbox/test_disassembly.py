"""Check the public atlas without a donor. Full reproduction is opt-in."""
from collections import Counter
import csv
import importlib.util
import json
import os
from pathlib import Path
import re
import unittest

import disassemble as atlas
import reference as ref


def rows(name):
    with (atlas.ROOT / name).open(encoding="utf-8", newline="") as fp:
        return list(csv.DictReader(fp))


class AtlasTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.summary = json.loads((atlas.ROOT / "coverage.json").read_text())
        cls.code = {}
        cls.labels = {}
        cls.sources = {}
        for path in sorted((atlas.ROOT / "listing").glob("*.lst")):
            lines = path.read_text().splitlines()
            cls.sources["listing/" + path.name] = lines
            for i, line in enumerate(lines):
                if not line or line.startswith(";"):
                    continue
                if line.endswith(":"):
                    name = line[:-1]
                    if name in cls.labels:
                        raise ValueError("duplicate label " + name)
                    cls.labels[name] = int(lines[i+1][:6], 16)
                    continue
                pc, mark, width, asm = line.split(maxsplit=3)
                p = int(pc, 16)
                if p in cls.code or (p >> 14) != (int(path.stem, 16) >> 14):
                    raise ValueError("duplicate or misplaced " + pc)
                cls.code[p] = mark, int(width), asm.split(";")[0].strip()

    def test_exact_partition(self):
        stats = self.summary
        self.assertEqual(stats["donor_sha256"], ref.SHA)
        self.assertEqual(len(self.code), stats["instruction_starts"])
        self.assertEqual(sum(m == "R" for m, _, _ in self.code.values()), stats["observed_starts"])
        boundary = 0
        counted = 0
        sizes = Counter()
        for r in rows("spans.csv"):
            start, end = int(r["start"], 16), int(r["end_inclusive"], 16) + 1
            self.assertEqual(start, boundary)
            self.assertEqual(end - start, int(r["bytes"]))
            self.assertGreater(end, start)
            sizes[r["kind"]] += end-start
            observed = 0
            if r["kind"] == "code":
                p = start
                while p < end:
                    mark, width, _ = self.code[p]
                    self.assertIn(mark, ("R", "S"))
                    self.assertIn(width, range(2, 24, 2))
                    observed += width if mark == "R" else 0
                    counted += 1
                    p += width
                self.assertEqual(p, end)
            self.assertEqual(observed, int(r["observed_code_bytes"]))
            boundary = end
        self.assertEqual(counted, len(self.code))
        self.assertEqual(boundary, ref.SIZE)
        self.assertEqual(sizes["code"], stats["code_bytes"])
        self.assertEqual(sizes["unclassified"], stats["unclassified_bytes"])
        self.assertEqual(sizes["code"] + sizes["unclassified"] + stats["structure_bytes"], ref.SIZE)

    def test_names_and_links(self):
        syms = atlas.symbols()
        self.assertEqual(len(syms), self.summary["named_symbols"])
        index = (atlas.ROOT / "index.md").read_text(encoding="utf-8")
        for pc, r in syms.items():
            name = r["label"]
            if r["kind"] == "interface":
                self.assertNotIn(pc, self.code)
            else:
                self.assertEqual(self.labels[name], pc)
                self.assertIn(f"[{name}](", index)
        for target in rows("entries.csv"):
            if target["listing"]:
                name, line = target["listing"].split("#L")
                self.assertEqual(self.sources[name][int(line)-1], target["label"] + ":")
                self.assertEqual(self.labels[target["label"]], int(target["pc"], 16))
        for label, name, line in re.findall(r"\[([\w_]+)\]\((listing/\w+\.lst)#L(\d+)\)", index):
            self.assertEqual(self.sources[name][int(line)-1], label + ":")
        for _, _, asm in self.code.values():
            for label in re.findall(r"\b(?:loc|sub)_[0-9A-F]{6}\b", asm):
                self.assertIn(label, self.labels)

    def test_calls_and_vectors(self):
        entries = {r["pc"]: r for r in rows("entries.csv")}
        calls = rows("calls.csv")
        self.assertEqual(len(calls), self.summary["call_edges"])
        self.assertEqual(len({r["pc"] for r in calls}), self.summary["call_instructions"])
        for r in calls:
            pc = int(r["pc"], 16)
            self.assertEqual(self.code[pc][2].split()[0], r["op"])
            self.assertEqual(entries[r["target"]]["label"], r["label"])
        seen = {r["label"] for r in calls if r["pc"] == "0x056C00"}
        self.assertEqual(seen, {"tpu7_callback", "qspi_irq_callback"})
        with (ref.ROOT / "vectors.csv").open(encoding="utf-8", newline="") as fp:
            for v in list(csv.DictReader(fp))[1:]:
                for col in ("boot_value", "application_value"):
                    address = v[col]
                    if int(address, 16):
                        self.assertEqual(entries[address]["kind"], "vector")

    def test_tasks_and_segment_lengths(self):
        tasks = rows("tasks.csv")
        self.assertEqual(len(tasks), 10)
        periods = {int(t["ticks"]): t for t in tasks if t["ticks"]}
        self.assertEqual(set(periods), {1, 2, 4, 8, 16, 80, 160})
        for t in tasks:
            self.assertEqual(int(t["initial_sp"], 16),
                             int(t["stack_base"], 16) + int(t["bytes"]) - 10)
            self.assertEqual(self.labels[t["task"]], int(t["entry"], 16))
        for interval, r in periods.items():
            visits = range(interval - 1, atlas.ROUNDS+1, interval)
            self.assertEqual((int(r["first_round"]), int(r["last_round"]), int(r["visits"])),
                             (visits[0], visits[-1], len(visits)))
        with (ref.ROOT / "segments.csv").open(encoding="utf-8", newline="") as fp:
            segments = {r["segment"]: r for r in csv.DictReader(fp)}
        checks = rows("segment_checks.csv")
        self.assertEqual([int(r["segment"]) for r in checks], [1, 2, 3, 4, 5, 7, 6])
        for pair in checks:
            original = segments[pair["segment"]]
            self.assertEqual(pair["start"], original["start"])
            self.assertEqual(pair["bytes"], original["size"])
            self.assertEqual(pair["end_inclusive"], original["end_inclusive"])

    def test_cpu32_table_forms(self):
        examples = (("f82e0140fffc", "tblu.w", "-4(a6), d0"),
                    ("f8001883", "tbls.l", "d0:d3, d1"),
                    ("f83035402000", "tblun.w", "(a0,d2.w), d3"),
                    ("f830094019b00000dce8", "tbls.w", "$00DCE8.l(d1.l), d0"),
                    ("f8380100be50", "tblu.b", "$be50.w, d0"))
        for raw, name, args in examples:
            data = bytes.fromhex(raw)
            self.assertEqual(atlas.table_op(data, 0), atlas.Op(len(data), name, args))
        for bad in ("f8000100", "f81001c0", "f8008000", "f83001400001"):
            self.assertIsNone(atlas.table_op(bytes.fromhex(bad), 0))
        items = rows("tables.csv")
        self.assertEqual(len(items), self.summary["table_sites"])
        for row in items:
            instruction = self.code[int(row["pc"], 16)][2]
            self.assertEqual(instruction.split()[0], row["op"])

    def test_reject_wrong_image_before_emulation(self):
        with self.assertRaisesRegex(ValueError, "different image"):
            atlas.generate(bytes(ref.SIZE))

    @unittest.skipUnless(os.environ.get("BLACKBOX_BIN") and importlib.util.find_spec("unicorn")
                         and importlib.util.find_spec("capstone"), "requires donor and both backends")
    def test_rebuild_every_generated_file(self):
        source = Path(os.environ["BLACKBOX_BIN"])
        files = atlas.generate(source.read_bytes())
        for path, text in files.items():
            self.assertEqual((atlas.ROOT / path).read_bytes(), text.encode(), path)


if __name__ == "__main__":
    unittest.main()
