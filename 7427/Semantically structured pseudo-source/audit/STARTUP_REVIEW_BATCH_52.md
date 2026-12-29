# Batch 52 — Joined reset and spark entry review

This batch closes the final two resident-entry rows at `$7100` and
`$A466` within the stock module-absent scope. Both use previously admitted
instruction modules. The native replays run recorded BMHM bytes, with
CONFIG, ADC results, timer flags and measured reference periods supplied as
fixture inputs. The frozen legacy C is unchanged.

| Entry and join | Reviewed behavior |
|---|---|
| `$FC29 → $7100 → $74D0` | Hardware reset selects the external reset vector. The ROM sets the stack and relocates the register base, then executes the regular retained-state, controller, serial and timer setup. With TCNT `$1234`, it arms TOC3 at `$123C` and reaches WAI with phase `$0E`. |
| `$74D0 → $74EA / $793D → $74D1` | WAI stacks one frame. The first REF and TOC3 wakeups each reuse a WAI frame and restore the entire saved state on RTI. The first timer pass advances to phase `$0F`, dispatches slot F, returns to `$7A51` and rearms TOC3 at `$156F`. |
| `$79FC → $A466 → $79FF` | The even scheduler group calls the spark root with `$79FF` on the stack. Load coordinates and MAP checks precede reference/run admission. The stopped path can transfer to `$AC51` and use the original return frame without publishing a new normal command. |
| `$A5E5 → $AB43` | The admitted normal path samples period and updates RPM filters, composes base and modifying terms, then forms the limited signed command. |
| `$AB44 → $ACA6` | Convert the command, publish four ordered timing words with four literal delay returns, then enter the EST monitor at `$ABCB`. Shared cleanup and RTS return to `$79FF`. |

## Joined runtime evidence

Two native histories supply REF then TOC3, or TOC3 then REF, as separate
wakeups. Both reach the first even pass at phase `$10` with a pending
reference. That pass consumes `$0050.5`, sets temporary fresh state
`$0050.2`, observes the first reference at `$0044.3` and takes the
`$AC51` alternate route. It returns through `$ACA6` to the scheduler. No
new normal command is issued on that pass.

The short-period history starts again from the reset vector. The fixture
supplies the measured period word `$0500` at `$3FC0` and repeats one REF
wake and one TOC3 wake for each phase. The stock threshold is `$0888`,
and the normal spark run admission count is 2. After first-reference
admission and two qualifying even passes, phase `$14` enters the normal
path. The running bit is set by ROM, and both extension sites remain
inactive. The trace records the following writes before the EST monitor
and the scheduler return.

| Store PC | Hardware word | Fixture result |
|---|---|---|
| `$ABAA` | `$3FE8` | `$FFFA` |
| `$ABBA` | `$3FE6` | `$FDF3` |
| `$ABC0` | `$3FDC` | `$0207` |
| `$ABC8` | `$3FF6` | `$FFFA` |

The existing reset/REF replays also cover COP-vector selection, repeated
REF coalescing, and the factory-admitted boot's different REF return.
The boot C/ROM comparison covers retained-state validation and failure
routes. The spark controller comparison covers resident alternate and
normal paths, monitor qualification, callback inputs and failed-operation
prefixes. The spark output comparison isolates build/publication completion
and the write order before the monitor.

## Legacy reconciliation

Twelve spark wrapper or grouped routines are now linked to their admitted
entry modules. `spark_prepare`, `spark_build`, `spark_publish` and
`spark_control` link to `$A466`. Their continuation or return conditions come
from the existing module chain and the joined replay. `spark_precompute`
links to `$A5E5`. `spark_terms`, `spark_composite` and `spark_calculate`
link to `$A700`. `spark_modifiers` links to `$A84E`, `spark_command` to
`$A9E0`, `knock_corrections` to `$AA33` and `spark_output` to `$AB44`.
The C wrappers express host function boundaries within the contiguous ROM
body.

The legacy `pcm_reset_entry` binding already had a scoped prelude row.
The separate `pcm_reset_sequence` orchestration remains pending. Its host
boundary ends at timer setup, while the reviewed ROM continues through
foreground wait and hardware-vector frames. The native join validates
recorded ROM execution. The target reset electrical behavior, actual
timer/REF interleavings, EST hardware timing, optional supplied module
bodies, and independent whole-image equivalence remain separate work.
