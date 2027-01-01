# OS 16263425: call-aware table coordinates

Exact 512 KiB donor SHA-256
`96944509df1f725a2b70af8ab8af9947c7fd7469efe9d9306679ac85ffd129cc`.
This pass extends [the original opaque-call axis analysis](table_axis_analysis.md).
The original CSV/JSON snapshot remains intact as independent earlier evidence.

## Normal-return contracts

The rooted original instruction map is re-decoded. From each direct callee
entry, follow every decoded branch and fallthrough. Admit a contract only if
all paths are finite, acyclic, fully decoded and end at RTS, using a whitelist
of explicit single-register destinations and read-only operations. Reject
indirect transfers, nested calls, unknown instructions, auto-increment or
decrement, writes to memory and A7, and unsupported addressing/control
registers. Record the complete PC list, digest of concatenated original
instruction bytes, return PCs and direct call counts in
[table_call_contracts.csv](table_call_contracts.csv). This admits 55 distinct
entries covering 222 direct call sites.

Preservation means the register is not written on any normal return path.
The excluded column includes A7 (deliberately untracked), not an assertion
that every excluded register changes. CCR is invalidated. Under the previous
ordinary nonaliased frame and stable RAM assumptions, a read-only helper does
not invalidate caller RAM/frame facts; frame facts require A6 preservation.
Where the existing arbitrary-entry interval pass establishes a tighter result
bound at all returns, that bound is recorded independently of caller state,
with no shared RAM assumptions. Divide exceptions, interrupt interleavings,
MMIO read side effects, caller stack aliasing, and whole-system RAM ownership
are outside the normal-return contract. No ABI or generic compiler convention
is assumed.

The three grid helpers $065300, $06536C and $065588 preserve A1–A6,
D2 and D4–D7; A0, D0, D1 and D3 are working registers. The byte-grid helper's
D0/D1 low word returns within 0–255. $065348 returns a D0 low word at most
4096, and $064B60 returns a D0 low word at most 1536; these are index
generators rather than opaque calls. They do not imply all values are
physical attainments. The 620 original-ROM helper replays exercise the
three grid routines over six X and six Y values each, plus all 256 byte
inputs for each of the two index producers. Seeded unrelated registers,
normal return stack behavior, reported return bounds and independent grid
arithmetic are checked. This is sampled CPU32 emulation, not bench hardware
validation, and not dynamic testing of all 55 leaf contracts.

## Re-analysis results

Enable these contracts in the local predecessor analysis. Keep opaque calls
for all other targets. The first pass uses the same 260-node / 110-depth
budget; then expand to 650 nodes / 250 depth at 51 candidate sites with
unbounded coordinates or over-stride X bounds. Retain earlier compatible
bounds when the new result is weaker. Refine only narrower intervals
consistent with retained observations; no replay conflict is admitted.
A larger slice independently recovers eight coordinates, four of them at
$02AD78/$02ADE6/$02AE56/$02AE66 without a helper summary.

| Coordinate status | Previous | Effective |
|---|---:|---:|
| Local | 308 | 346 |
| Shared-producer conditional | 76 | 77 |
| Direct-writer conditional | 18 | 20 |
| Unbounded | 77 | 36 |
| Total | 479 | 479 |

443/479 (92.48%) are now bounded. 41 newly bounded and three previously
bounded coordinates tightened; 304 bounded coordinate views agree with
retained original-ROM replay extrema. No physical axis unit or allocation
is inferred from a bound alone.

| Lookup view | Previous | Effective |
|---|---:|---:|
| Curve-base compatible envelopes | 250/297 | 257/297 |
| Grid calls with both axes bounded | 44/65 | 61/65 |
| Grid calls with stride-compatible envelope | 34/65 | 51/65 |
| Curve logical knot budgets replay-tight | 111 | 116 |
| Grid X/Y logical budgets replay-tight | 16 | 17 |

Examples:
- $03FE08 release fraction grid at $B886: A4 carries the pressure coordinate
  0–2048 through $06536C; A1 carries $FF9C68 (conditional ECT axis 0–4096).
  This recovers the 9×17 envelope with an 18-byte row stride and agrees with
  the independent existing fuel-film model. It is not a new allocation claim.
- $0356DA/$0356F2 at $9EC6 and the related $9E06/$99EE/$9E66 byte-grid
  calls reuse bounded register/frame coordinates through successive
  $065588 calls: X <= 2559, Y <= 1791, 11×8 nonzero-weight upper knot
  budget, 12-byte stride. Retain the distinction from physical allocation.
- $046B4E at $DF06: X upper 4095 -> 1280, which fits six word columns.
  Y upper 3584 is still conditioned on the screened $FFA43A direct word
  stores; logical envelope 6×15. No ownership or initialization proof.
- $0258D4/$0258E2/$0258EE recover the D6/D5 index bound 15360 across the
  earlier word-grid lookup. $0430F8/$04318A recover separate input
  conversion results from $065540 and $065348.

Ten over-stride grid X views remain (including one newly bounded broad
views and the now-resolved $046B4E removed from this category). Four grid
calls still lack complete coordinates: $028636, $03E298, $03FE40 and
$03FF8C. The exact original constant-gated $03FE40 byte-grid option has no
path in this local model; do not count it as globally unreachable or invent
dimensions for changed calibration switches. The $B752 floor retains its
previous independently reviewed 9×17 role, while the automatic call-aware
bound still does not reproduce it. Preserve these distinctions.

## Files and next steps

- [Effective axis inventory](table_axis_call_bounds.csv), 
  [changed coordinates and summarized callsites](table_axis_call_changes.csv)
- [Raw 260-node call-aware result](table_axis_call_raw.csv)
- [Updated mathematical envelopes](table_axis_call_shapes.csv)
- [Summary](table_axis_call_pass.json), [producer receipts](table_axis_call_producers.csv),
  [direct writer receipts](table_axis_call_direct_writers.csv)
- [Regression tests](test_table_axis_call_pass.py)

Reproduce with the exact donor:
```sh
python blackbox/table_axis_call_pass.py "$BLACKBOX_BIN" --out /tmp/call-axis
BLACKBOX_BIN="$BLACKBOX_BIN" python -m unittest discover -s blackbox -p 'test_table_axis*.py'
```

Next: handling of balanced stack save/restore and memory-writing helpers,
not assuming preservation of their memory writes; source domain gates for
the 10 over-stride X cases; $A358 alternate origin selection, physical
breakpoints and result scales, storage ownership. The 36 unresolved views
still include option-dependent and unsupported local operation paths. The
existing semantic ledger is revised with explicit former-record history;
no new executable coverage or modified firmware is claimed.
