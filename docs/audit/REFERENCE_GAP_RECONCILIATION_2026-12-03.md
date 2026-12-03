# Reconciliation of 456 source-reference gaps — 2026-12-03

Frozen source baseline 5acbd852. The 456 gaps form 29 contiguous
groups. The [explicit machine-state supplement](../../pseudo-source/reference/reference_gap_pseudocode.md)
represents all 456 PCs in typed pseudo-code, with literal branch destinations,
register/stack effects and recorded instruction bytes. The
[per-PC mapping](../../maps/source_fidelity/reference_gap_mapping.csv)
identifies existing C context.

Direct source inspection found the shared diagnostic, adaptive-memory and
temperature-filter algorithms already implemented. Their index entries often
name only the first instruction. Small groups are existing inline operations,
RTS/RTI leaves, a foreground branch and an optional call sequence. The supplement
preserves the literal machine effects without changing compiled controller code.

| Measure | Before | After supplement |
|---|---:|---:|
| Index reference PCs | 14,067 | 14,067 |
| Explicit supplemental PCs | 0 | 456 |
| Total rooted address accounting | 14,067 | 14,523 |
| Unaccounted rooted reference PCs | 456 | 0 |

This is 100% **address accounting**, not 100% semantic fidelity. The high-level
C and low-level supplemental representation need reconciliation and review.
In particular FDIV exceptional results/flags, live CCR/stack, interrupt admission,
opaque call boundaries and named RAM aliases require explicit review. The 44
alternate candidates, partial startup and external frontiers remain separate.
No semantic ledger certificate or production behavior changes in this update.

Verify exact PC/byte/statement coverage and source-context file existence:
    
    python tools/source_fidelity/check_gap_supplement.py

This check is intentionally pinned to the gap population; changes require review.
