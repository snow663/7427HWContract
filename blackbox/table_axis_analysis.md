# OS 16263425: Q8 table-axis and shape-envelope analysis

Exact private donor SHA-256
`96944509df1f725a2b70af8ab8af9947c7fd7469efe9d9306679ac85ffd129cc`.
This is the next stage following [table inventory](table_inventory.md).
No allocation is asserted solely from table address adjacency, and no
calibration bytes have been written.

## First broad axis pass

All 77,321 rooted instruction starts are re-decoded from the exact source
and their widths compared with the retained PC map. For 349 fixed/encoded
indexed curve sites and 65 grid calls, build a bounded backward predecessor
slice (up to 260 instructions, depth 110), then propagate unsigned interval
facts forward over its recognized edges. Each external/cut/indirect target
and call boundary starts with unknown state. Opaque calls and instructions
invalidate state. Partial byte/word register writes preserve independent
low-subregister bounds; absolute-short sign extension, big-endian direct
memory, word division, comparison-conditioned branches, modular arithmetic,
explicit clamps and frame-local variables are modeled conservatively.
Loop joins widen; exhausted budgets fail closed. This is a local sequential
software analysis under fixed original ROM, ordinary nonaliased stack frame
and stable RAM between modeled accesses: not interprocedural, interrupt-
complete, alias-complete or physical-controller proof.

| Axis coordinate category | Views |
|---|---:|
| Local bounded interval with no shared-axis assumptions | 308 |
| Conditional on reviewed shared-axis producer contract | 76 |
| Conditional on derived direct-word-store contract | 18 |
| Unbounded beyond raw 16-bit width | 77 |
| **Total** | **479** |

402 of 479 (83.92%) have a tighter upper bound than the raw 16-bit domain.
This is 308/349 curve sites and both axes of 44/65 grid calls. 284 bounded
coordinate views have original-ROM replay observations; **none** of their
retained observed extrema contradict the reported intervals. 148 observed
maxima equal the inferred maximum; 163 observed maxima reach the same
nonzero-weight knot budget. The selected test observations are a check,
not proof that all physical or reachable index values were exercised.

## Shared index generators

14 previously reviewed shared RAM index contracts are recorded with
writer PC, code-derived maximum and role. All 14 producer upper bounds
were reproduced from local original instructions. Examples:

| RAM | Writer | Q8 index calculation | Upper |
|---|---|---|---:|
| FFA1CA | 025708 | min(3840, engine speed word/8) | 3840 |
| FFA1CE | 02571C | min(3328,A1CA) | 3328 |
| FFA1CC | 025758 | clamp(A1CA-256,0,3584) | 3584 |
| FFA1B2 | 02578C | clamp(MAP word/4-768,0,4608) | 4608 |
| FFA18C | 0366E6 | Starting coolant code × 16 | 4080 |
| FF9A3A | 036706 | Operational coolant code × 16 | 4080 |
| FF9A3C | 036758 | Nonlinear operational coolant axis | 4096 |
| FF993A | 02DED0 | min(4096, engine speed word/8) | 4096 |
| FF995A | 05DCAC | Piecewise vehicle-speed coordinate | 2816 |
| FF992A | 05DF78 | ECT x*16 up to 176; else min(4608,x*32-2816) | 4608 |
| FF9956 | 05DF90 | TFT byte × 16 | 4080 |
| FF9940 | 05DFC2 | min(3072, IAT byte × 16) | 3072 |
| FF9C84 | 03FD52 | (clamp(MAP word,4096,20480)-4096)/8 | 2048 |
| FF9C68 | 064F02 | ECT × 16 except 255 maps to 4096 | 4096 |

The engine-speed conversion in [engine_reference.md](engine_reference.md)
is approximately 5.12 internal counts/RPM, so one Q8 knot at RPM/8 is about
400 RPM. The vehicle-speed conversion in [vehicle_accessory.md](vehicle_accessory.md)
is 159 internal counts per km/h. Coolant/IAT/TFT coordinates retain their
internal temperature code axes unless a diagnostic conversion and applicable
fallback/selector path have been established. MAP grid increments likewise
retain internal pressure counts here. A source listed by the abstract pass
may influence a clamp predicate, not simply be the numerical axis input.

The conditional pass uses the reviewed contracts **only as assumptions
at RAM reads**, not proof of startup order or invariant validity against
aliased writes. Another pass screens unresolved direct RAM-word sources:
all explicitly decoded overlapping direct writes must be ordinary exact
word MOVE/CLR stores whose local upper bounds are narrower than 65535.
11 sources passed. These yield 18 additional conditional coordinate bounds.
Computed pointers, aliases, interrupts and initialization remain outside
that ownership proof. The direct-writer candidate list is persisted, not
silently relabeled as semantically identified signals.

## Table shape views

For Q8 coordinate upper bound U, the nonzero-weight knot budget from base
zero is ceil(U/256)+1. A hardware-table interpolation pair is modeled as
fetching floor(U/256)+2 elements, even when the fraction is zero. Grid
row width is physical stride divided by element width; X and Y Q8 bounds
remain distinct. A grid whose X upper budget exceeds row stride is a
loose/unresolved envelope, NOT an oversized table. A conditional bound is
kept as conditional when aggregated.

| View | Local envelope | Conditional envelope | Other/unresolved | Total |
|---|---:|---:|---:|---:|
| Encoded curve base | 188 | 62 | 47 | 297 |
| Grid call | 24 | 10 | 31 | 65 |

The 47 curve exceptions are 38 unbounded-coordinate views and nine
indexed-origin/mixed-width views. The 31 grid exceptions are 21 with
unresolved coordinates and ten with an X bound exceeding the row stride.
111 eligible curve views have replay-tight logical knot budgets and 16
eligible grid calls have replay-tight X and Y knot budgets. Tightness is
with respect to the bound and checked emulator inputs, not allocation or
proof of all alternate pointer-base paths.

The shape CSV stores mathematical/row-stride upper envelopes, separate
pair-fetch upper envelopes and observed budgets. In 178 eligible views the
pair-fetch envelope can exceed the logical row/curve envelope; no extra
padding is assumed or made tunable. As an example, the VE candidate
$00800C reproduces a 13×9 logical view and the ordinary/low-throttle spark
call $025A66 a 19 active ×16 view with 20-byte physical stride. The $B256
base mixture call reproduces 9×17; $B4F2 fuel-storage grid likewise 9×17
conditioned on its shared ECT index. The release/floor grids retain their
prior independently reviewed shapes even though this deliberately opaque
call analysis loses A4/A1 across helper calls. Do not overwrite older
evidence with a less precise automated result.

## Next work

- Prove the preserved-register contract across $06536C, $065588 and other
  calls, and re-run the 77 remaining coordinate views with verified
  call summaries; in particular recover the common A4/A1 fuel-grid axes.
- Trace the ten overly broad grid X bounds to their upstream domain gates
  (including $043BE0, $00FBA0 family and $046B4E). Differentiate
  physical input domain and arithmetic limit; do not shrink a proven upper
  bound to the nearest neighboring table.
- Resolve pointer-family admission through $A358 and the remaining indexed
  base origins. Trace table result consumers for output units/gain roles.
- Preserve separate startup RAM failure/remainder executable worklist.

## Files and reproduction

- [Coordinate intervals and source references](table_axis_bounds.csv)
- [Reviewed shared-axis contracts](table_axis_producers.csv)
- [Direct writer hypotheses and bound receipts](table_axis_direct_writers.csv)
- [Shape and pair-fetch envelopes](table_axis_shapes.csv)
- [Axis statistics](table_axis_bounds.json), [shape statistics](table_axis_shapes.json)

```sh
python blackbox/table_axis_bounds.py "$BLACKBOX_BIN" --out /tmp/axis
python blackbox/table_axis_shapes.py --out /tmp/shape
BLACKBOX_BIN="$BLACKBOX_BIN" python -m unittest discover -s blackbox -p 'test_table_axis_bounds.py'
```

The shape generator consumes the checked project snapshot; the original-ROM
test independently regenerates the complete bound scan and compares every
row. Physical calibration definition admission still requires exact
allocation, ownership, signedness, axis and result scale. Executable
coverage is unchanged by these data/axis analyses.
