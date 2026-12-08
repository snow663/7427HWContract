# Batch 14 — running reference and shared return

Baseline 1b35365d3aaae1e838063b08a80be045fdc43bf9; all three batch 13 final workflows passed. 143 rooted starts, three legacy routine mappings, zero new resident-entry mappings (internal paths). Whole REF wrapper remains pending joined runtime review.

- 7650: Enrichment zero bypasses age update. Saturating age avoids FF rewrite, two ASLA instructions use only second carry for coordinate FF, F4C1 preserves B across second lookup. High product byte compared with live age; memory INC wraps and count reread precedes threshold; CLR and underflow clamp explicit.
- 7696: Split latch 0053.6, packet-updated 0051.0 and bank latch 0051.7 remain distinct. Explicit wrap increment and reread of split counter 0829, separate 082A clear, threshold reads on different paths and calibration rereads via live Y. Actual calls alternate through 773B/7754 with live bank-latch check; no abstract loop counter.
- 7765: Read 3FFA word once, ORAA live 0073 then clear 0073.6 before testing request; preserves distinction between saved A and cleared memory. F479 intermediate store then final STD006A. Extra guard 003F.4 independently gates two real JSRs, strict greater-than packet clear. Shared literal RTI at 77C6 owns all crank/run exits.

Joined static REF audit: 357 contiguous original starts from 74EA through 7874, 89 branch/jump edges, 14 direct JSR continuations, 8 distinct admitted callees. All local branch destinations, direct jump targets and return continuations checked against admitted anchors. Factory path JMP FC11, shared ordinary RTI 77C6. This is not execution of the new representation.

Historical 2502 full REF comparisons, 143 I/O failures, 38 direct timer tests retained, not rerun. No full formal review or BIN changes. Next: joined machine-state histories, persistent state producer/consumer review and remaining startup/interrupt integration.

Cross-module branch/jump edges (source,target):
- 74EE -> FC11
- 752E -> 7535
- 7532 -> 7650
- 754F -> 77C6
- 75F5 -> 7630
- 7628 -> 7630
- 764D -> 77C6
- 7653 -> 7696
- 767A -> 7696
- 7685 -> 7696
- 76D9 -> 7765
- 76F1 -> 7765
- 76F6 -> 7765
- 773E -> 7765
- 7757 -> 7765

Direct calls (source,target,return):
- 7557 -> F4C1 -> 755A
- 7569 -> 7827 -> 756C
- 75B2 -> F550 -> 75B5
- 75D1 -> 785A -> 75D4
- 762D -> 8548 -> 7630
- 7663 -> F4C1 -> 7666
- 7673 -> F4C1 -> 7676
- 773B -> 77F7 -> 773E
- 774C -> 785A -> 774F
- 7754 -> 77C7 -> 7757
- 7789 -> F479 -> 778C
- 77BB -> 77C7 -> 77BE
- 77BE -> 77F7 -> 77C1
- 784F -> F550 -> 7852
