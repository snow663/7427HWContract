# Alternate candidate reconciliation — 2026-12-03

All 44 alternate starts (74 bytes) match the recorded BMHM ROM evidence.
All four regions are represented in the
[alternate pseudo-source](../../pseudo-source/reference/alternate_instruction_pseudocode.md)
and [per-PC map](../../maps/source_fidelity/alternate_instruction_mapping.csv).
No rooted caller was invented.

| Population | Accounted addresses |
|---|---:|
| Rooted source references | 14,067 |
| Rooted machine-state supplement | 456 |
| Alternate machine-state supplement | 44 |
| Total decoded starts | 14,567 / 14,567 |

The independent scalar formula for the previously uncalled F564 routine
is rounded unsigned Q8 saturating multiply, D_out=min(FFFF,(D_in*X_in+128)>>8);
X_out=(D_in*X_in+128)>>16. This retains an important register clobber
that a scalar-only translation would miss. Literal stack effects remain in
the supplement. The original recorded byte sequence passed 2,169 operand pairs against the
scalar oracle in [CI run 47173620906](https://github.com/snow663/7427HWContract/actions/runs/47173620906)
at b09a7f4: D/X/Y/SP/PC and NZVC checked. The same job confirmed 44/44 alternate
starts, 74/74 alternate bytes, and zero rooted address-accounting gaps.
This is scoped legacy-CPU replay, not independent physical processor proof.

Consolidation is at the provenance layer: baseline.py now emits a unified
address-accounting CSV joining all existing indexed source references,
456 rooted supplemental statements and 44 alternate statements, with
module context. No executable C changes or fabricated scheduling.
The original 456-gap figure remains visible as historical index coverage;
unaccounted rooted PCs after supplement is separately reported.

Next: review semantic completeness of high-level source, including machine
state annotations, partial startup and external boundaries. 100% decoded
address accounting is not 100% independently verified semantic fidelity.

Follow-up: rooted supplemental CLR statements now preserve the operand read
before the write, in accordance with the existing ISA conformance test.
FDIV exceptional D is explicitly indeterminate with the known Z/V/C
contract, rather than a guessed numerical remainder. Rooted supplemental
byte validation also checks the recorded ROM evidence, not only the map.
