# Batch 44 — Scheduled gear selection and output handoff

Baseline `34ba8c6`. This batch admits 414 rooted instruction starts across 12 modules. Both slot paths run the same stock gear selector at `$D4EB` before calling the previously reviewed `$C514` output publisher. The native replay starts at the dispatcher table and verifies its `$7A51` return.

| Factory scope | Reviewed behavior |
|---|---|
| `$7ABD–$7AC6`, `$7B3D–$7B43`, `$F5CF–$F5DB` | Slot 3 runs its optional hook and marker before the shared pair of calls. Slot B enters the shared pair directly. |
| `$D4EB–$D5B5` | Refresh diagnostic reactions and clear source history. Try nonzero fault scalar, range override, kickdown and normal curve in order. Resolve speed and optional RPM gates before saving the tentative threshold. |
| `$D5B7–$D69E`, `$E562–$E57B` | Apply fault overrides, track tentative direction, enforce downshift holds, cap by range, then publish the service or normal gear and event state. |
| `$D7E5–$D83F`, `$D840–$D8A6` | Preserve separate main and floor cold corrections in the normal and kickdown speed thresholds. Keep the native descriptor-failure return. |
| `$D8A7–$D8CD`, `$D980–$D9B6` | Preserve descriptor miss cursor versus null selection, signed cold offset, gain and saturation for the upshift RPM word. |
| `$D8CE–$D8EF`, `$D8F0–$D8FD` | Resolve the carry-qualified range override and the zero-on-miss fault scalar. |

## Significant findings

- **SF-178.** With `$0086.6` set, slot 3 calls supplied code at `$1806` and pushes `$F5D6` as the continuation. After it returns, the firmware writes `$F7` to `$0F00`, then runs gear selection and board output. Slot B does not run the optional prefix. The native fixture supplies a returning hook that only writes the service selector.
- **SF-179.** The source bits at `$0084` are written before the speed decision. A failed upshift followed by consideration of a downshift can leave source bits for both directions. Upshift accepts speed and RPM equality, with `$FF` as its speed sentinel. Downshift requires strictly lower speed, with zero as its sentinel.
- **SF-180.** An inhibited downshift reaches `$D65A` and reloads the live gear. The native witness changes the gear after the off-age comparison and verifies the reload. The tentative downshift bit can remain set while the normal event bits stay clear.
- **SF-181.** The range cap runs before the service override. The slot 3 fixture uses a range that caps normal selection at gear 1, then provides service selector 5. Factory code clips the selector to 4, publishes gear 3 and `$0187=$FF`, leaves ordinary shift event bits clear, and hands the new gear to `$C514`.
- **SF-182.** For the kickdown RPM helper, a stopped descriptor search passes its live cursor to cold correction. A selected null passes zero. The signed cold correction handles magnitude `$8000` and saturates the resulting unsigned sum.

## Verification

- **4,216 C/ROM comparisons passed.** The 2,004 joined/retained cases exercised all 602 resident starts reachable from the slot pair, including all 558 reachable from `$D4EB` and its callees. The 414 new starts are in that exercised set.
- A further 1,298 direct-helper comparisons cover pointer wrap, returned X, signed offsets, rounding and saturation. The 914 provider-failure prefixes compare ordered operations and state at interruption of the host transaction stream.
- Three directed native tests verify real scheduler and optional call frames, marker and output order, the speed equality boundary, and the inhibited-downshift reload. The legacy slot contracts also passed.

Existing ownership remains with the diagnostic reactions, shared descriptor/gain and lookup helpers, and `$C514`. The replay checks software state and publications. The external module's actual firmware, broader interrupt histories, physical solenoid behavior and independent full equivalence remain open.

**Checkpoint.** Trace the scheduled movement and shift observation paths at `$B334` and `$B367`, including the related learning qualifiers exercised in their shared ROM replay.
