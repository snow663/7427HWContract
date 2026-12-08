# Resident closure candidates — batch 1

Isolated host-C translations for seven unresolved entries in the published
436-routine development census. The exact ROM authority is the committed
BMHM byte evidence (SHA-256 6188975246cf0042979f3a1694e3d43a2985a1452e7547a3b9e8a66d10e65004).
Use the existing factory instruction interpreter and logical RAM fixture to
compare return channels, complete retained RAM snapshots and ordered provider
writes, including injected write failures. The shared CPU, private HC11 stack,
fixed read fixtures and absence of asynchronous interleaving limit the claim.
No native compiler or direct flashable image is involved.

```sh
cmake -S pseudo-source/closure-candidates -B /tmp/7427-closure -DCMAKE_BUILD_TYPE=
cmake --build /tmp/7427-closure --parallel 2
python3 pseudo-source/closure-candidates/compare_batch1.py /tmp/7427-closure/pcm_closure_batch1
```

The new functions are not yet bound into AE85 or the canonical source index.
Do not decrement the implementation census until integration and regeneration.
The candidate tests must pass at the exact reviewed head before integrating.

## Batch 1 verified; batch 2 staged

PR #54 exact head `29e7b8e` passed 5,351 comparisons, 106/106 local instruction
starts and 34/34 conditional outcomes (run 46140522005). It was merged as
`aeaa3c0`; canonical source/index integration remains pending.

Batch 2 adds E7C7, E808, E847, E8C8, EB81, EBC0, ECCC and EF2B. Replay
`python3 pseudo-source/closure-candidates/compare_batch2.py /tmp/7427-closure/pcm_closure_batch1`.
The code 72 magnitude operation preserves the literal NEGB/NEGA/SBCA sequence,
including its low-byte-zero behavior; do not normalize it to conventional abs.
No batch 2 pass or canonical mapping is claimed until the gate succeeds.

## Batch 2 corrected and batch 3 staged

The EF2B failing witness is retained: a set 1C.3 engine-speed fault
suppresses qualification rather than bypassing the subsequent engine-speed
comparison. The corrected batch-2 candidate run 46144567435 passed 2,614
comparisons, 242/242 local instruction starts and 176/176 branch outcomes.

Batch 3 stages AEA4, B018, B089, B1F0, B23C, C483, E58C, F420, F5A2 and the
joined AE85 prefix (not yet the F781/F64E service tail). The test uses a fixed
logical device fixture, records mask and nominal delay effects, and adds the
0800..08FF RAM snapshot for 0814 publication. It reports coverage holes;
mid-pair changing capture values still require explicit device witnesses.
No batch 3 test result or canonical implementation promotion is asserted.

## Canonical input integration

The three passing candidate groups link the single canonical source bodies under src/transmission; the batch headers are compatibility aliases only. The scheduler's supplied-prefix default remains unchanged. Explicit opt-in selects the resident prefix for a coherent logical-address provider. This does not certify the full AE85 service join. Regenerate audit inventory and rerun exact-head checks before merging.

## Pressure/TCC reconciliation

The pressure candidates now link against the merged canonical input library.
Temperature compensation uses the recovered A/B order at B673, and B6AD uses
F4A4's capped, scaled curve, not the fixed 16-step entry. Existing failing
witnesses remain in the replay. The four pressure bodies are still staged.

## Pressure/TCC integration

The exact staged head f6395b9 passed 3,557 pressure/TCC ROM/C comparisons
(run 46172445958), with 604/787 instruction starts and 215/280 conditional
outcomes. It recorded six raw writes at BA52 outside the declared internal/GEN
RAM domain under inconsistent randomized histories; no physical behavior is
certified for them. The four bodies now move into canonical single-routine
files, with test-only stderr tracing removed. Preserve uncovered edges and
require exact-head replay, regenerated audit tables and full regression.
