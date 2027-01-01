# OS 16263425: path-sensitive table access contracts

Donor SHA-256: `96944509df1f725a2b70af8ab8af9947c7fd7469efe9d9306679ac85ffd129cc`.
The exact private 512 KiB donor is unchanged. This is a refinement of
`table_axis_call_analysis.md`; earlier CSV snapshots remain immutable.

## Results

| View | Before | After |
|---|---:|---:|
| Bounded Q8 coordinates | 443 | 474/479 |
| Local bounds | 346 | 367 |
| Conditional bounds | 97 | 107 |
| Unbounded | 36 | 5 |
| Compatible grid call envelopes | 51 | 63/65 |
| Compatible curve base envelopes | 257 | 281/297 |
| Normal-return helper contracts | 55 | 274 |

31 previously unbounded axes and eight already bounded axes tightened.
44 target callsites; all 65 grid calls now have bounded X/Y.
317 bounded views have retained replay observations; no new selected
bounds conflict with them. 123 curve and 21 grid replay knot budgets
are tight relative to the effective envelope. Neither the numerical
bounds nor the knot budgets establish backing allocation, editing
ownership, physical scaling or live option enablement.

## Method

* New 219 complete acyclic direct leaf normal-return contracts span
  342 direct callsites. Matched long MOVE/MOVEM saves and restores
  retain pristine incoming register provenance; no unmatched stack
  operations, nested calls, unknown exits, indirect stores or cycles
  accepted. Direct stores restricted to ordinary RAM 0xFF9800..0xFFD7FF;
  known hardware apertures excluded. Store widths invalidate overlapping
  memory facts; CCR and unproven registers are not preserved. A7 is
  untracked; ordinary nonaliased stack and normal return are assumptions.
  CSV receipts include every instruction PC and an original-byte digest.
* Disjunctive forward interval transfer splits unsigned addition and
  subtraction around carry/borrow and signed comparison at the sign
  boundary; handles signed/unsigned word division and guarded
  single-register long division. Multiple-register/unsupported cases
  fall back conservatively. Path state budget 20, backward depths
  12/24/48/110/250, arbitrary slice-root inputs, bounded CFG size.
  Retain previous stronger results and reject contradictions with replay.
* Source copy certificates prove A4/A1 sole reaching definitions for
  B624 and B752 grids via preserved-register helper summaries; X <= 2048,
  Y <= 4096 conditional on 9C84 and 9C68. This does not establish that
  the B624 original ROM option path executes.
* Conditional direct writer bounds and induction are deliberately
  distinct from unconditional local intervals. A96A <= 21365 (two
  direct store sites); A984 <= 20480 (fallback grid 86EC, 9x4
  nonzero-weight cell envelope and constant). The four direct 9CA0
  stores select these sources. BE86 <= 0x5400 is an inductive
  invariant, conditional on initial range and the input producer
  bounds. The blend has four predecessors: two bounded MAP paths
  and two capped adjusted candidate paths, with sole reaching prior
  estimate in D7 and ROM 850A fraction 26. All three direct BE86
  stores covered; constant writes also in range. Four 3-column grids
  now have X <= 512 under that invariant. This is not an initialization,
  interrupt, alias, or scheduling proof.
* Joint A30C/A38A <= 32640 invariant: scaled temperature byte (x128),
  ROM F142 default, and bounded mutual-copy writers. Requires both
  initial values bounded. FBA0 at 05EA1C now has X <= 4080.
  AFE0 <= 5760 direct writer constrains 043BE0 X to <= 3840.

## Validation

`test_table_axis_path_pass.py`: conservative rejection and memory
overlap tests, exhaustive byte-box carry/borrow checks, signed division
boundary checks, exact CSV/JSON regeneration, 192 selected original-ROM
leaf replays (six helpers), and 3165 original-ROM signed-axis,
temperature conversion, fallback interpolation and barometric
blend trials. These samples check the specified paths, not all
possible execution or initialization states.

## Resume

Unbounded curve inputs remain at 0303B8 (EEC8), 0303C4 (EED4),
033648 (E132), 03FF38 (2243E), 044C76 (8DE6). FBA0 grid at
055420 and 0618E6 still has X <= 8191 (33 columns) despite the
encoded 17-element stride; trace B4AA/B48C pointer-selected producer
curves and their input-domain guards rather than clamping to stride.
11 base views remain indexed-origin/mixed-width. Resolve A358
alternate origins; establish physical axes/result scales, storage
ownership, and ordinary RAM initializer/alias constraints.
No change to the executable coverage map, donor, or calibration.
