"""Read-only stock graph regression witnesses, including counterfactual omissions."""
from pathlib import Path
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "semantic-graph"))
from graph import Graph, HERE, profile, read_json, show, validate
from impact import analyze, reachable, select
from memory import expand, mask_at
from publish import publish, resource_indexes


class SemanticGraphTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.g = Graph()
        validate(cls.g)

    def test_snapshot_matches_every_extracted_property(self):
        self.assertEqual(publish(self.g, check=True), len(self.g.nodes) + 12)

    def test_inventories_are_not_interchangeable(self):
        g = self.g
        self.assertEqual((len(g.nodes), len(g.legacy), len(g.code)), (388, 465, 14567))
        self.assertEqual(len(g.summary["legacy_pending"]), 9)
        self.assertEqual(g.summary["modules_without_primary_legacy_symbol"], 42)
        self.assertEqual(len(g.summary["groups"]), 15)
        self.assertEqual(g.nodes["7FD8"]["legacy"],
                         ["pcm_fuel_air_charge", "pcm_fuel_base", "pcm_fuel_base_publish"])
        self.assertIn("7431", g.legacy["pcm_reset_sequence"]["context"])
        for name in g.summary["legacy_pending"]:
            item = show(g, name)
            self.assertIsNone(item["node"])
            self.assertIn("host_contract", item["legacy"])

    def test_resident_entry_is_not_always_a_procedure_root(self):
        g = self.g
        self.assertIn("ABCB", g.nodes["ABCB"]["resident_entries"])
        self.assertNotIn("ABCB", g.nodes["ABCB"]["procedure_contracts"])
        self.assertIn("stack", g.nodes["746C"]["procedure_contracts"]["746C"])
        self.assertNotIn("746C", g.nodes["746C"]["resident_entries"])

    def test_alternate_ownership_and_noncontiguous_entries(self):
        g = self.g
        live = reachable(g, set())
        self.assertEqual(len(live), 14523)
        self.assertEqual(g.nodes["7AA5"]["entry_points"], ["7AA5", "A5D8", "FF90", "FF93", "FF96"])
        self.assertEqual(g.edges["FF90.jump.9899"]["stream"], "alternate")
        self.assertFalse(set(g.nodes["F564"]["starts"]) & live)
        self.assertEqual(g.sites["F56A"]["binding"], "alternate_frame")
        self.assertEqual(expand(g.sites["F56A"]), [])

    def test_control_and_irq_inputs(self):
        g = self.g
        self.assertEqual(len(g.frontiers), 9)
        self.assertEqual(g.edges["vector.FFE4"]["target"], "793D")
        self.assertEqual(g.edges["vector.FFFE"]["target"], "FC29")
        self.assertEqual(g.edges["vector.FFFE"]["destination"], "FC1F")
        self.assertEqual(g.sites["FC29"]["write_mask"], "80")
        self.assertEqual(g.edges["FC2C.jump.7100"]["destination"], "7100")
        self.assertEqual(g.edges["vector.FFD8"]["destination"], "FC3A")
        self.assertEqual(g.edges["vector.FFD8"]["target"], "FC44")
        self.assertEqual({e["slot"] for e in g.edges.values() if "slot" in e}, set("0123456789ABCDEF"))
        self.assertEqual(g.edges["FAA5.callback.wordRAM[038E]"]["continuation_if_return"], "FAA7")
        self.assertEqual(g.edges["A9E4.call.1812"]["hook"]["guard_pc"], "A9E0")
        self.assertEqual(g.sites["FABC"]["binding"], "runtime_pointer")
        self.assertEqual(expand(g.sites["FABC"]), [])
        self.assertEqual(sum("initialize" in e for e in g.edges.values()), 6)

    def test_real_fuel_fallthrough_and_contextual_pointer(self):
        g = self.g
        self.assertEqual(g.find("802F"), "7FD8")
        self.assertEqual(g.find("pcm_fuel_base"), "7FD8")
        self.assertEqual(g.nodes["7FD8"]["size_bytes"], 90)
        self.assertEqual(g.nodes["7FD8"]["incoming"], ["7FD5.fallthrough.7FD8"])
        self.assertEqual(g.edges["802F.fallthrough.8032"]["destination"], "8032")
        self.assertEqual(g.edges["7FE4.call.F550"]["arguments"]["7D4B"]["X"], "entry_SP-1")
        self.assertEqual(g.edges["7FF1.call.F550"]["target_local_reads"], ["A", "SP", "X"])
        for addr, pc in (("0238", "F558"), ("0239", "F551")):
            self.assertIn("7FE8", g.resources[addr]["writers"])
            self.assertEqual([(b["call"], b["access_pc"]) for b in g.resources[addr]["via_call"]],
                             [("7FF1", pc)])
        self.assertEqual(g.sites["802F"]["bytes"], ["024E", "024F"])
        self.assertNotIn("802F", g.resources["0250"]["writers"])

    def test_egr_conditions_hardware_and_refresh(self):
        g = self.g
        self.assertEqual(g.sites["CE07"]["requires"], ["CDF8.not_taken", "CDFC.taken"])
        self.assertEqual(g.sites["CE00"]["requires"], ["CDF8.not_taken", "CDFC.not_taken"])
        self.assertEqual(g.sites["CDF8"]["read_mask"], "10")
        self.assertEqual(g.sites["CE0C"]["width"], 16)
        self.assertEqual(g.edges["7A1C.call.CDF7"]["schedule"]["nominal_period_ticks"], "2")
        for address in ("3FD8", "3FD9"):
            self.assertEqual(g.resources[address]["writers"], ["715B", "CE0C", "FB82", "FBAB"])
        self.assertEqual(g.resources["103D"]["window"], "init_before_relocation")
        self.assertEqual(g.resources["1800"]["window"], "external_select")
        self.assertEqual(mask_at(g.sites["74A2"], "01AF", "write"), 0)
        self.assertEqual(g.sites["F318"]["effect"], "conditional_clear")

    def test_checksum_compression_preserves_every_byte(self):
        g = self.g
        data = resource_indexes(g)
        flat = {addr: r["readers"].copy() for idx in ("ram", "hardware", "calibration", "rom")
                for addr, r in data[idx].items()}
        for pc, stride in data["checksum"].items():
            for addr in expand({"stride": stride}):
                flat.setdefault(addr, []).append(pc)
        self.assertEqual({k: sorted(v) for k, v in flat.items()},
                         {k: v["readers"] for k, v in g.resources.items()})

    def test_removal_does_not_accept_refresh_or_disjoint_bits_as_producers(self):
        g = self.g
        r = analyze(g, ["CDF7"])
        items = r["obligations"]
        self.assertIn("device_or_external.CE0C", items)
        self.assertIn("incoming.7A1C.call.CDF7", items)
        self.assertIn("lost_reader.004F.7D78.CDFC", items)
        self.assertNotIn("lost_reader.004F.7D7B.CDFC", items)
        self.assertNotIn("lost_reader.01AF.74A2.CE07", items)
        edge = analyze(g, ["D1F6"])["obligations"]["lost_writer.01AF.D2AE.CE07"]
        self.assertEqual(edge["other_retained_writer_candidates"], {"F318": "FF"})

    def test_transmission_cut_reaches_service_and_spark(self):
        r = analyze(self.g, profile(HERE / "profiles/transmission-review.json"))
        self.assertEqual(len(r["removed"]), 73)
        items = r["obligations"]
        for key in ("incoming.7A14.call.AE85", "outgoing.AE9D.call.F781",
                    "outgoing.AEA0.call.F64E", "lost_reachability.F781", "lost_reachability.F64E",
                    "lost_writer.015A.DBDF.A816", "lost_writer.015A.DBDF.AADC"):
            self.assertIn(key, items)
        self.assertEqual(items["lost_writer.00A4.D9CA.A808"]["overlap"], "02")
        self.assertEqual(items["lost_writer.00A4.D9CA.AAE8"]["overlap"], "12")
        self.assertFalse(r["build_authorized"])
        self.assertEqual(len(items), r["unresolved"])

    def test_bad_selectors_and_duplicate_fields_are_rejected(self):
        for selector in ([], ["group.bad"], ["pcm_fuel_base"], ["802F"], ["pcm_mask_irq"]):
            with self.assertRaises(ValueError):
                select(self.g, selector)
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "bad.json"
            path.write_text('{"mode":"analysis_only","remove":["CDF7"],"remove":[]}')
            with self.assertRaises(ValueError):
                read_json(path)

    def test_decisions_are_scoped_and_evidence_is_required(self):
        ids = ["CDF7"]
        result = analyze(self.g, ids)
        decision = dict(id="write.CE0C", decision="retain", reason="Test record",
                        evidence="test_egr_conditions_hardware_and_refresh")
        review = dict(fingerprint=result["fingerprint"], decisions=[decision])
        checked = analyze(self.g, ids, review)
        self.assertEqual(checked["unresolved"] + 1, result["unresolved"])
        self.assertFalse(checked["build_authorized"])
        with self.assertRaises(ValueError):
            analyze(self.g, ["D1F6"], review)
        for decisions in ([decision, decision], [{**decision, "id": "unknown"}],
                          [{**decision, "evidence": ""}], [{**decision, "decision": "ignore"}]):
            with self.assertRaises(ValueError):
                analyze(self.g, ids, {**review, "decisions": decisions})

    def test_missing_and_stale_snapshot_fail(self):
        with tempfile.TemporaryDirectory() as d:
            path = Path(d)
            publish(self.g, path)
            publish(self.g, path, check=True)
            (path / "nodes/emissions/CDF7.json").write_text("{}")
            with self.assertRaisesRegex(ValueError, "stale"):
                publish(self.g, path, check=True)
            (path / "nodes/emissions/CDF7.json").unlink()
            with self.assertRaisesRegex(ValueError, "missing"):
                publish(self.g, path, check=True)
            (path / "nodes/stray.json").write_text("{}")
            with self.assertRaisesRegex(ValueError, "Orphaned"):
                publish(self.g, path)


if __name__ == "__main__":
    unittest.main()
