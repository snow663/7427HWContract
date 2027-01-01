# OS 16263425 ROM table and data-reference inventory

Exact private 512 KiB donor SHA-256
`96944509df1f725a2b70af8ab8af9947c7fd7469efe9d9306679ac85ffd129cc`.
This is a table-location/relationship inventory, not a complete commercial
calibration definition. No ROM bytes or values are exported by the inventory.
All addresses are file offsets in the identity-mapped ROM.

## Static full-code pass

Decode every one of the 77,321 rooted starts in the retained PC map, checking
its instruction width. Capstone 5.0.7 handles ordinary CPU32 instructions and
the existing CPU32 decoder handles line-F interpolation. For base-suppressed
indexed instructions, inspect the actual extension word, index register,
scale and displacement width; signed 16-bit base displacements above $7FFF
refer to the high bus aperture, **not** low-ROM data. A read, address load,
write or unresolved direction is distinguished where possible.

| Distinct address tier | Count |
|---|---:|
| Curve/grid/dispatch table base (structural or direct operand evidence) | 440 |
| Indexed data/address or pointer-selected grid candidate | 438 |
| Previously reviewed structure, not already in table tier | 36 |
| Other pointer origin candidate | 73 |
| Direct data references only, not identified as tables | 2,731 |
| Code/fill address origins, not tables | 14 |
| **Distinct referenced or reviewed base addresses** | **3,732** |

5,540 reference rows at 5,516 distinct instruction sites, including 13
pointer-family slot-to-grid candidate relations. 473 CPU32 TBL instruction
sites: 337 fixed ROM curves, 12 indexed ROM curves, 114 pointer/local
sources, seven fixed non-ROM sources and three register blends. The 349
direct ROM curve sites index 297 distinct encoded bases. 65 grid helper
call sites, 78 local predecessor-origin rows, 68 statically/previously
observed grid bases; two call sites need pointer-array resolution.

123 reviewed dispatch table views collapse to 75 distinct ranges. These
and the pointer-cell/metadata views retain the prior reviewed bounds, even
where ranges overlap or differ from the encoded base. Address counts are
not counts of independently allocated tables: scalar references, pointer
arrays, interior addresses, overlapping views and alternate base expressions
are deliberately retained separately. No automatic allocation or patching.

## Checked original-ROM lookup replay

21 existing suites, 1,031 original-ROM fixtures; all original assertions and
retained report comparisons passed. Capture effective base and Q8 coordinate
from the same CPU state used by the successful existing host TBL handler.
At grid helper entry, capture A0, D0, D1, D2 and caller return address;
reconstruct the two pair-fetch intervals. All modeled grid-entry predicted
bytes are present in the union of actual host TBL pair-fetch bytes. That
cross-check is a union check, not a per-call return proof. ColdBoot-derived
fixtures can include direct test calls. No physical ECU or modified ROM.

| Evidence | Result |
|---|---:|
| Curve instruction sites with successful ROM pair reads (excludes internal grid row helpers) | 263 |
| Of these, pointer-source curve sites newly resolved at runtime | 27 |
| Grid calls with observed entry arguments | 41 of 65 |
| Distinct effective curve bases | 286 |
| Distinct effective grid bases | 47 |
| Union of effective curve/grid bases | 333 |
| Already in static table tier | 236 |
| Additional effective bases (including shifted origins) | 97 |
| Actual modeled TBL byte union in low directory segments | 6,785 |
| Exact observed-footprint views including internal row addresses | 787 |

The actual host pair fetch includes neighbors even with zero interpolation
weight. This is **not** a 6,785-byte table-size estimate or proof that every
observed address is semantically part of the nominal table. No inference
of full allocation, dimensions, or safe edits from observed min/max alone.
A subset of static candidates could be resolved by more runtime coverage.
The previous 51,484 low-directory bytes remain a provisional data-region
classification; this study only locates referenced data within it.

## Pointer-selected families

Three grid calls can now be followed through ROM pointer arrays:

| Pointer array | Load → grid caller | Storage candidates | Observed distinct bases |
|---|---|---:|---:|
| $023BA0 | $043BBA → $043BE0 | 2 | 2 |
| $023A74 | $062852 → $062878 | 4 | 1 |
| $022A10 | $051A2A → $062538 via $0624F6 | 7 | 6 |

$043B88 writes 1 and $043BAA clears $FFADC0. $043BBA reads
`ROM[$023BA0+4*ADC0]`, then the byte-grid helper at $065588 uses
stride 18. Both selection paths were observed ($F4D0/$F602).
The direct writer scan does not exclude arbitrary aliased writes.

$062852 reads `ROM[$023A74+4*A358]`; four consecutive data pointers
have 18-byte-stride word-grid layout. Only $11672 was observed, so the
other three are layout candidates and the complete selector admission is
unproved. $051A2A loads `ROM[$022A10+4*A358]`; $051A32 passes A0
to $0624F6, whose $062538 uses the signed-word grid helper with 34-byte
stride. Seven consecutive ROM data pointers are present, six observed
($13114 through $13466 as listed in the CSV); slot zero remains a layout
candidate, **not** a claim about a valid selector or complete grid.
The two pointer runs in prior unclassified space are not silently added to
the frozen executable partition.

## Retained files

- [Base address index](table_bases.csv), [individual code references](table_references.csv)
- [TBL instruction sites](table_instruction_sites.csv), [grid call/source index](table_grid_origins.csv)
- [Reviewed structure views and newly found pointer-run candidates](table_structures.csv),
  [pointer family slots](table_pointer_families.csv)
- [Previously established nominal shapes and roles](table_known_shapes.csv):
  first 16 named calibration views, including VE, coolant enrichment,
  fuel-film and both spark grids. Other bases are deliberately unnamed.
- [Per-consumer lookup footprints](table_access_footprints.csv),
  [per-suite/group observations](table_replay_observations.json.gz),
  [static statistics](table_inventory.json), [replay statistics](table_replay_inventory.json)

Reproduce from original donor with pinned Capstone/Unicorn and existing
suite verifiers:

```sh
python blackbox/table_inventory.py "$BLACKBOX_BIN" --emit /tmp/table-static
python blackbox/table_replay_inventory.py "$BLACKBOX_BIN" --out /tmp/table-replays --jobs 4
python blackbox/combine_table_replays.py /tmp/table-replays --out /tmp/table-merged
```

The combine stage uses the checked static artifacts from the project. Tests
verify snapshot regeneration and footprint union. These data mappings are
separate from executable, control-flow and validated semantic byte coverage.

## Next batch

1. Trace index producers/clamps for the remaining 297 fixed curve bases and
   all grid call sites; establish actual row/column counts, axis units and
   output scales. Detect zero-weight endpoint fetches that cross logical
   rows and keep allocation vs mathematical shape distinct.
2. Resolve remaining pointer-based interpolation and 438 indexed candidate
   bases by local pointer provenance, then targeted replays. Classify table
   vs array, descriptor, scalar or alias. Prove $A358 selector admission in
   both pointer families and distinguish gating from layout.
3. Map remaining direct data addresses and ROM data groups into subsystem
   contracts. Do not infer unreferenced tables only from numeric patterns.
   Inspect the 37 unclassified executable-space intervals and distinguish
   valid packed records/pointer arrays from accidental address-like words.
4. Build a tuning-definition candidate only for data with established bounds,
   signedness, scale, semantic role and safe calibration ownership.
