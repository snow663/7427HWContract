# Idle-specific O2 feedback — OS 16263425

Follow-up to [transient fuel](transient_fuel.md) and [idle control](idle_control.md), using the same exact [read-only ROM](reference.json). This distinguishes implemented code from its active factory calibration: no patched ROM or invented calibration values are used.

## Low-pressure/low-speed branch, not simply closed throttle

At $02E814–$02E830 the upstream O2 worker sets $9B2F if fast MAP $9CA0 < ROM $AAB2=14336 and VSS $9A8E < ROM $AAB4=1024. Both comparisons are strict. This qualification is different from the idle-air closed/slow gate. In this branch $9B30 is forced to zero, bypassing the normal airflow-to-feedback-axis transform, so the feedback tables use the lowest airflow-axis row even when actual $9B66 is nonzero.

The raw corrected sensor bytes, raw rich flags, filter, filtered rich flags, bounded errors, integrator, cell selection and final per-bank multiplier remain the paths already described in [transient_fuel.md](transient_fuel.md).

## Speed-change classification

$05C156–$05C170 produces a signed longword $9A86 = current $9A94 - the speed from two calls ago ($9AB8), then shifts $9AB6 into $9AB8 and current into $9AB6. This is a speed difference over two worker invocations, not a measured acceleration in RPM/s. The [45 cases](idle_oxygen_speed.csv) verify the subtraction and history, including negative results and full unsigned-word input extremes.

When $9B2F is set, $02EA28–$02EB22 combines this change and signed idle-speed error $A286 (actual minus target). All four donor speed thresholds AB62/AB64/AB66/AB68 are 128 internal counts (~25 RPM). With E=RPM error and C=two-sample speed change:

| Condition | Class |
|---|---:|
| E > +128, C < -128 | 1 |
| E > +128, otherwise | 2 |
| E < -128, C > +128 | 1 |
| E < -128, otherwise | 0 |
| -128 <= E <= +128, C > +128 | 2 |
| -128 <= E <= +128, C < -128 | 0 |
| both within inclusive ±128 | 1 |

The intermediate class lives at caller stack frame -$A(A6), not a named global RAM byte. For each bank combine that class with raw rich/lean state (raw rich flags $9B28/$9B29):

| Speed class | Lean bank | Rich bank |
|---:|---:|---:|
| 0 | 2 | 0 |
| 1 | 1 | 1 |
| 2 | 0 | 2 |

Bank-specific class bytes are -$8(A6) and -$7(A6). The 324 [class cases](idle_oxygen_class.csv) execute the original instructions through the branch boundary, check all three local bytes, and include equality boundaries, opposite bank richness and signed change extremes.

## What the code supports vs. what the donor uses

At $02EB28–$02ECE6, if $9B2F AND ROM byte $ABCE is nonzero, the alternative proportional calculation uses ABD0 (index min(air,2621)*32/41) and ABE2 (error/8). Multiply their results in Q11, cap at 4096. Apply bank-specific class 0 scalar AC00/AC02 or class 2 scalar ABFC/ABFE, unity for class 1; then use the ordinary loop-mode gain AC04 and rich sign. The alternate gain is **not executed for this donor** because ABCE is 0. The static alternative is not promoted to dynamically verified behavior under a changed calibration.

The integral path always has the class-dependent idle period additions at $02ED12–$02ED40 and $02EEB6–$02EEE4, before the ordinary due comparison. They add AB98, AB9A or AB9C for class 0, 1 or 2 respectively, saturating on carry. The idle step uses AB9E instead of ABA0. Exact donor calibration:

| ROM | Role | Value |
|---|---|---:|
| ABCE | Alternative idle proportional selection | 0 |
| AB98 | Class 0 added period | 0 |
| AB9A | Class 1 added period | 0 |
| AB9C | Class 2 added period | 0 |
| AB9E | Idle integral increment magnitude | 16 |
| ABA0 | Ordinary integral increment magnitude | 16 |

**Therefore RPM-error/rate classification currently has no additional P or I effect in the identified donor**. It still selects the idle-specific feedback axis zero; the ordinary gain and period tables act at that index, and the normal fuel feedback and learned multipliers continue to operate. This is not an assertion that idle fuel is independent of RPM everywhere: other mixture, air-demand and trim-cell mechanisms still affect delivery.

## Full worker replay

The [full-worker snapshot](idle_oxygen_full.csv) records 768 rows representing **96 independent 40-call sequences (3,840 original worker executions)**. The matrix crosses exact MAP and VSS thresholds, three airflow values, all four tested loop modes, two opposing bank input patterns and varying signed speed-error/change. Low-MAP/low-speed is admitted in 24 sequences (192 retained rows), all others use ordinary flow index. The independent reference reuses the verified ordinary O2 model at the forced zero index only after asserting ABCE=0, all three added periods=0, equal integral steps and zero transform at zero airflow. It compares filter states, targets, P/I values, applied LTFT, commanded total, residence and cell state against the unmodified original parent.

Combined 45 difference, 324 class and 768 full-worker rows = **1,137**. [Verifier](idle_oxygen.py), [tests](test_idle_memory.py).

```sh
python3 blackbox/idle_oxygen.py "$BLACKBOX_BIN"
```

This establishes the stock calibration's behavior in the selected complete-worker cases. Special trim overrides, alternate calibrated P selection, rear learning and actual closed-loop engine dynamics remain outside this matrix.
