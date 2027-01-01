# Coordinated DFCO: fuel cut, spark retard and signed airflow — OS 16263425

This closes the five-state $9932 path left open in [idle transients](idle_transient.md), linking the previously verified [fuel-cut request](fuel_control.md#6-deceleration-request-dfco-candidate) and [spark deceleration worker](spark_control.md#final-spark-hierarchy-and-deceleration). The immutable 512-KiB donor identity is in [reference.json](reference.json). All tests execute its unmodified program/calibration. No live controller or engine dynamics are modeled.

## 1. Actual task ordering

The **2-tick worker at $04825E** has the following static order:

| Call site | Callee traced | Result |
| --- | --- | --- |
| $048280 | $03A460 → $03A6E0 → $0411C0 | DFCO eligibility, entry/re-entry countdown, $9D49 request and $9D46 sudden/low-speed exit indication |
| $0482B6 | $061F42 → $061F60 → $05CB66 | Fuel command scale $B4AE, using current request and **previous** spark-side $9A1E |
| $0482BC | $0256D4, dispatch at $02693A–$026CA2 | Spark state $9A2C, retard and updated $9A1E cut latch |
| $0482C2 | $02DE72, $02E31E–$02E4B0 | Five-state signed air term $9932 |
| in $02DE72 | $02E5A8–$02E638 | Barometrically scaled base demand and signed addition to $992E |

The distinction between request and latch matters: stock AF16=2048 and AF1A=0 mean the usual fuel-command scale stays 2048 when the request first becomes true. The spark worker later asserts its own latch as the signed angle crosses calibrated thresholds. The **next** fuel-scale call sees that latch and changes $B4AE to zero. A separate hard fuel inhibit can also zero the scale, but does not by itself start this airflow state machine. This sequence is verified at individual existing worker boundaries, in their static task order; the full task and interrupts are not simulated.

## 2. Five-state airflow machine

A table of five longword destinations at ROM $023ABC dispatches by byte $98E0:

| State | PC | Purpose |
| --- | --- | --- |
| 0 | $02E342 | Await admitted coordinated cut |
| 1 | $02E382 | Approach positive initial reserve |
| 2 | $02E3B2 | Hold and adjust initial reserve |
| 3 | $02E3E8 | Track signed RPM target |
| 4 | $02E430 | Remove correction on exit |

Inputs and state:

| Location | Role |
| --- | --- |
| $9D49 | Current DFCO request |
| $B4AE | Current fuel-command scale |
| $9A1E | Spark-side fuel-cut latch |
| $9D29 | Debounced active-low discrete input |
| $9D46 | Sudden transient / low-RPM / selector exit indication |
| $993A | RPM table coordinate min(4096, $9A94/8) |
| $995A | VSS table coordinate from $05DC62 (see idle_transient.md) |
| $9932 | Signed retained airflow correction |
| $9934 | Signed target correction |
| $9962 | 16-bit start of initial hold |
| $9960 | 16-bit most recent tracking/decay update |

### Entry and initial reserve

State 0 requires **all** of $9D49 != 0, $B4AE == 0, and $9A1E != 0. Interpolate signed BFDC at $993A into $9934. If nonzero, dispatch state 1 immediately in the same call; if zero, go straight to state 3. The stock table is positive at every point (1311 to 6554); the zero-target branch is not reachable with an ordinary donor index.

State 1 calls the previously omitted helper at **$0633CC–$063408**. Its instructions independently decode to a symmetric signed slew: from $9932, add/subtract BFDA=328 each call, saturate signed overflow and stop exactly at $9934. The target is held from entry, not recalculated during this first ramp. Once equal, store $9962=now and enter state 2 (BFFE=1120 in the donor). If $9D29 is already asserted, skip that positive ramp/hold and dispatch state 3 instead.

State 2 recalculates BFDC from the current RPM each call, slews toward it through the same helper, and checks whether (now16 minus $9962) modulo 65536 is at least BFFE. If due, or if $9D29 is asserted, enter state 3 immediately. A changed RPM target does not restart the hold clock.

### Signed tracking (state 3)

At $02E3EE–$02E41E, interpolate C000 on the RPM index into $9934. Separately interpolate C022 at the VSS index. This is a Q8 interpolation weight for the retained signed error, not an absolute air decrement:

```
target = signed_curve(C000, RPM_index)
weight = unsigned_curve(C022, VSS_index)
air = rounded_signed_blend(previous_air, target, weight/256)
9960 = now16
```

All twelve C022 table entries are 5 in this donor, so the stock blend fraction is about 1.953% of the difference per invocation. Interpolation rounding can leave a small residual around the target: the directly replayed example below approaches -8167 against a target of -8192.

The two signed target surfaces are distinctly different, as the calibration values show:

| RPM index | Approx. RPM | Initial BFDC | Tracking C000 |
| ---: | ---: | ---: | ---: |
| 0 | 0 | 1311 | 1638 |
| 256 | 400 | 1311 | 1638 |
| 512 | 800 | 1311 | 0 |
| 768 | 1200 | 1311 | -1311 |
| 1024 | 1600 | 2458 | -3932 |
| 1280 | 2000 | 3604 | -5898 |
| 1536 | 2400 | 4751 | -6881 |
| 1792 | 2800 | 6226 | -8192 |
| 2048–4096 | 3200–6400 | 6554 | -8192 |

Raw RPM words use 5.12 counts/RPM; min(4096, raw/8) maps each 256 index counts to roughly 400 RPM. Airflow numbers are donor internal counts, not IAC steps or measured mass flow. The positive initial and negative sustained demand show a staged handoff, rather than a constant air add during fuel cut.

### Exit and recovery (state 4)

At $02E31E, any nonzero state is forced to 4 when the request disappears. State 4 does **not** restart entry if the request returns before the correction reaches zero.

- If C03A or C03C is zero, clear the correction. Both are nonzero in the stock donor.
- If $9D46 is true and the retained correction is negative, clear it at once. Positive correction still follows timed recovery.
- Otherwise wait for unsigned 16-bit elapsed time from $9960 >= C03C=32. Subtract C03A=655 from a positive correction, or add it to a negative one. Clamp at zero; write $9960=now. There is no multi-step catch-up on one call.
- When $9932 reaches zero, return to state 0. $9934 and old timestamps are not cleared by that return.

$065850 tests the elapsed-time boundary with interrupts masked; when elapsed > requested period it temporarily writes now minus period to the supplied timer. The calling recovery branch replaces this with now after applying its one step. Both state-2 and state-4 timing use modular 16-bit subtraction. The timer matrix includes just-before/equal/just-after and wrap cases.

## 3. Source of the skip/advance input

$9D29 is produced by **$0616EC**, called at $063DE0 from $063DDE (which has a call site at $053A10). It reads **$FFC000 bit 6**, active low, and updates the 16-bit debounce count $9D2E.

- While pin high and $9D29 clear, reload count 5.
- When pin goes low while clear, decrement each invocation; at zero assert $9D29 and reload 76.
- While pin low and asserted, reload 76.
- When pin goes high while asserted, decrement until zero, clear $9D29, $9D32 and $9D2A, reload 5.

The count is a decrementing word, not saturating when artificially initialized to zero. The retained zero-count edge cases verify wrap. $063DDE separately handles an armed high-VSS countdown ($9D32/$9D30/$9D2A); $066372 initializes $9D32. Other consumers include $03C0E6 and $04FE68. These support a switch/vehicle-state role but do not establish whether the physical pin is brake, clutch, or another input. No such pin name is promoted from inference.

The integrated replay injects this bit and executes its actual debounce worker once per synthetic round to demonstrate early-ramp bypass. Its actual task cadence is not equated to the two-tick worker.

## 4. Where this airflow changes the IAC demand

$060850 prepares barometric coefficients from $BE86 (see [idle memory](idle_memory.md)). $02E5A8–$02E638 executes:

```
9928 = min(32767, (98FE * 9926) / 2048)
9930 = saturate_s16(trunc(s16(9902) * s16(9932) / 2048))
9910 = min(32767, (9900 * 9908) / 2048)
992E = clamp(9928 + 9930 + 9954 + 9910, 0, 32767)
```

The signed correction is **outside the base subtotal** $9926. It has its own BARO gain from ROM $BA7C, so a negative term can reduce the total demand to zero without producing a negative IAC command. The exact writer at $06088A stores $9902. The earlier position conversion from $992E remains in [idle control](idle_control.md). The new sum matrix includes both signed extremes and barometric range endpoints with original arithmetic execution and no changes to the calibration tables.

## 5. Coupled chronology — actual ROM workers

Example from the retained sequence with base spark 320 (20°), initial raw RPM 24000 (~4688 RPM), VSS=6000, no early input advance, normal exit. Synthetic initial base subtotal=6000, other term=500 and BARO=20480 (unity gains). The supplied software tick starts at 65000 and wraps during the sequence.

| Call index | Request | Fuel scale | Spark latch | Air state | Signed air | Total air |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 0 | 0 | 2048 | 0 | 0 | 0 | 6500 |
| 241 | 1 | 2048 | 0 | 0 | 0 | 6500 |
| 302 | 1 | 2048 | 1 | 0 | 0 | 6500 |
| 303 | 1 | 0 | 1 | 1 | 328 | 6828 |
| 322 | 1 | 0 | 1 | 2 | 6554 | 13054 |
| 882 | 1 | 0 | 1 | 3 | 6266 | 12766 |
| 1229 | 1 | 0 | 1 | 3 | -8167 | 0 |
| 1230 | 0 | 2048 | 0 | 4 | -8167 | 0 |
| 1437 | 0 | 2048 | 0 | 0 | 0 | 6500 |

With the same initial conditions but a sudden low-RPM/MAP recovery at 1230, state 4 instead clears the negative correction on that very call, returning total air to 6500. With the debounced input asserted before cut, the same sequence bypasses the initial positive ramp and hold, entering state 3 immediately at call 303 with correction -160. The total demand and angle here are software values, not measured electrical output or vehicle behavior.

## 6. Reproduction and scope

| Evidence | Retained rows |
| --- | ---: |
| [State boundaries and gates](idle_dfco_edges.csv) | 3840 |
| [Timer wrap, equality and exit](idle_dfco_timers.csv) | 1080 |
| [Discrete input debounce](idle_dfco_input.csv) | 372 |
| [Signed contribution and final demand](idle_dfco_sum.csv) | 960 |
| [Coupled DFCO chronology](idle_dfco_sequence.csv) | 2394 |
| **Total** | **8646** |

The 36 coordinated sequences each execute 1670 rounds (60120 rounds total), in each round executing the original input, request, fuel scale, spark dispatch, air dispatch, BARO and sum workers. Each original instruction range is compared to an independent arithmetic/state reference, reusing the previously verified fuel-request and spark reference models. The retained CSV includes every mode/major latch transition plus spaced samples. No fake scheduler boot, altered ROM, or bypass of the actual boot-time inhibition is claimed.

[Verifier](idle_dfco.py) and [tests](test_idle_dfco.py):

```sh
python3 blackbox/idle_dfco.py "$BLACKBOX_BIN"
python3 -m unittest discover -s blackbox -p test_idle_dfco.py -v
```

The [adaptive idle follow-up](idle_adaptive.md) verifies upstream $A2B0/$A2AE target contributors and learned-air redistribution. The [range and scheduler follow-up](idle_state.md) verifies the shift-air contribution and checks target, air and IAC state from reset through actual task execution with synthetic sensor stimulus. Real inputs through the complete scheduler, a fully integrated DFCO scenario and the actual fuel and IAC electrical boundary remain open. Keep the 7427 and 7060 maps separate.
