# Batch 23 — Slot 7 background idle air and desired RPM

Baseline `5623c13`. Slot 7 calls $9E99 at $7B21 and normally resumes at $7B24. The original call frame spans the background stages. The modeled host stages below have separate names for navigation. Only the JSR instructions push new frames.

| Factory entry | Reviewed behavior |
|---|---|
| $9E99 | Test $004F.7. Stopped jumps to $A29A. Running calls $989C before falling through to $9EA3. |
| $989C / $9250 | Service override preserves both outputs. Coolant curve selection, wrapped byte additions and downward slew precede the switch. The helper preserves A and B while returning PORTD.2 in carry. The target at $0857 and stall threshold at $0868 have different calculations. |
| $9EA3 | Scale both cold words only after strict speed qualification. The raw DFCO divider decrements before its zero test; only subtraction borrow clears the transfer flag. |
| $9EEA / $9226 | Capture on/off baselines under the two-bit context gate. Timer updates depend on phase. The enable helper initializes only an inactive kicker and always clears $004B.7. |
| $9FDE | Bound high bytes select cold decay. An old delay of one decrements to zero on this pass and delays decay until the next call. The warm path samples the selected integral high byte into its snapshot. |
| $A12D | Hold precedes AC qualification. Unlike the DFCO divider, an AC divider already at zero admits decay immediately. |
| $A154 | Queue the opposite gear first and the opposite AC state second. The latter subtracts full words; PULB restores a bound and preserves the subtraction flags used by BLS. Work words and flags are visible before application to a learned cell. |
| $A288 / $A29A | Age each nonzero hold at $A288. Both entries select the gear bank, read its no-AC snapshot, then sample the AC bit and optionally read the AC snapshot. Publish at $086A and return through the original frame. |

The reviewed legacy C bodies agree with these decisions for their declared fixture inputs. The machine notation retains intermediate reads, flags and stack effects that the host interfaces collapse. Existing $920E, $F550 and $F4C1 coverage is reused. No new hardware address role or calibration change was identified.

**Coverage.** 408 contiguous background starts and 143 new desired/helper starts. Ten modules, nine legacy routines and four resident entries admitted. The separate eight-start disable helper at $920E brings the legacy differential suite's scope to 559 starts. The shift lamp at $ACA7 remains the fifth slot 7 callee to review.

**Validation.** The permanent publication test runs 24 directed ROM histories covering both entries, four gear/AC contexts and three hold pairs. It checks the exact low-memory read sequence, writes, return PC and stack pointer. An additional local instruction comparison exercised every new statement with 32 seeded register/RAM states (17,632 comparisons), checking registers, CCR, PC, SP and ordered writes against the repository interpreter, using its arithmetic primitives. These checks do not cover interrupt interleavings or physical stepper response.
