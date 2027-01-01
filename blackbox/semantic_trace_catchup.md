# Semantic ledger catch-up — Blackbox OS 16263425

Source snapshot: GitHub main `396b752547bc512a8d0d05ac44cd02992f595e17`.
GitHub compare reported no commits after the previously published shutdown
batch; the work here fills gaps in the semantic index of the existing source
studies, rather than claiming to have newly reverse-engineered those workers.

## Append-only checkpoint

| Measure | Before | After |
|---|---:|---:|
| Immutable batches | 4 | 7 |
| Current graph records | 13,281 | 24,518 |
| Relationships | 3,769 | 9,596 |
| Evidence records | 4,815 | 7,211 |
| Supported/hypothesis semantic claims | 177 | 320 |
| Open questions | 31 | 37 |

Batch 5 indexes 291 retained artifacts and 242 study sections. All 158
top-level CSVs (151,595 retained data rows) and all 15 disassembly CSVs
(5,697 rows) have evidence references, grouped by owning subsystem. Report
sections cite their explicit local source links. These rows are indexed,
not duplicated as observations or treated as distinct ROM instructions.

Batch 6 grounds all 150 diagnostic items (including raw Dxxx metadata rather
than invented P-codes), 193 direct diagnostic helper callsites (adjacent
literal argument remains a hypothesis), 27 raw QSPI channels, 23 PID cases,
eight static QSPI read descriptors, 12 quiet transaction groups, both
256-slot vector tables, seven directory segments and hardware access maps.
Original metadata, PID directory records, vector values, direct diagnostic
JSRs and segment sums were checked against the exact private ROM. Six
previously grouped unresolved QSPI bytes also have individual open questions.
The source's static or optional branches remain static/optional.

Batch 7 adds 142 reviewed worker/region claims and typed relationships from
the completed studies: reference and MAF sampling, airflow prediction,
base/film/delta fuel, feedback/learning, spark and timing publication,
idle target and IAC movement, learned reserve and park, speed/accessory/fan
state, diagnostic lifecycle and serial/QSPI/flash boundaries. The
address-anchored links denote routine or internal region contracts; they
do not imply that every access occurs at the region-entry instruction.
External signal identity and actual hardware behavior remain unresolved.

## Validation and reproduction

- Exact ROM SHA-256: `96944509df1f725a2b70af8ab8af9947c7fd7469efe9d9306679ac85ffd129cc`.
- Ledger head: `9b4ca30af38121a2d46a78fe5946de4443c52df1d66665c015fbc10a977f88d8`.
- Verified all 6,530 path/hash evidence references, with zero mismatches;
  the trace helper verified the entire chain and original-byte evidence.
- [Catch-up tests](test_semantic_trace_catchup.py) verify source inventory,
  DTC identity, QSPI channels, vectors, cross-system edges and coverage rules.
- [Portable seven-batch ledger](checkpoints/blackbox_romtrace_ledger_9b4ca30a.zip)
  was restored to a clean directory and verified against the donor. The archive
  contains the ledger, not the private ROM. Source artifacts are tracked in
  this repository alongside it. Preserve the previous recovery archive.

[Historical builders](semantic_trace_catchup.py) and
[worker contracts](semantic_trace_contracts.py) require the specific expected
predecessor graph. Do not rerun them on an already advanced ledger. New
findings are new append batches. No existing event or evidence source was
rewritten in this import.

The actual ROM interval coverage is unchanged: 184,738 decoded bytes,
18,700 control-flow-reviewed bytes, and 38 bytes explicitly semantic/validated
under the deliberately conservative prior interval criteria, out of 524,288.
The broad set of reviewed historical contracts is indexed, but not falsely
counted as complete control-flow closure or measured physical validation.

## Resume

The remaining work queue stays focused on alternate resets, per-monitor
admission upstream of common fault reporting, full scheduler-driven DFCO and
physical interfaces. The six unnamed QSPI channels remain individually open.
