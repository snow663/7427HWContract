# OS 16263425 · Idle target contributors and learned-air redistribution

Exact donor SHA-256: `96944509df1f725a2b70af8ab8af9947c7fd7469efe9d9306679ac85ffd129cc`. This extends [idle target and feedback](idle_control.md), [four-mode learning](idle_memory.md), [transient airflow](idle_transient.md) and [DFCO coordination](idle_dfco.md). The original CPU32 instructions are replayed in bounded workers using independent arithmetic and synthetic input/retained states. No ROM patch, tool authentication change or vehicle output is involved.

## 1. Target producer ordering

The 16-tick worker at $02D4D6 calls $05DC62 (VSS coordinate and reserve decay), $05DF50, then $02A806 with D0.B = $98C9 (combined closed-throttle/slow-vehicle qualification) and D1.B = $98EF (slow vehicle). Inside the latter the argument bytes are saved at -9(A6) and -7(A6). The remaining target inputs are reached in this order:

| Range | State or output | Meaning |
| --- | --- | --- |
| $02A90A–$02A96A | $A29F | TFT-dependent minimum target latch |
| $02AB44–$02AC6C | $A2C6/C8, $A29C/D/E | Secondary startup RPM offset and hold/decay |
| $02AC6C–$02AF1E | $A2C2/C4, $A29B, $A297 | Long-idle RPM offset and state |
| $02AF1E–$02B0EA | $A2B0/B6, $A30A | Low-voltage RPM offset with dwell and curve gate |
| $02B0EA–$02B178 | $A2AE, $A2F4 | Bank 2 applied LTFT-triggered RPM offset |
| $02B178–$02B28C | $A28A | Additive ramp already verified in transient report |
| $02B2A6–$02B2C2 | $A284 | Speed add; zero if the actual caller's $98EF is set |
| $02B2C2–$02B36A | $A2A0, $9D8A/B/C, $A28F | Shared command and forced target selection |

$A2B0 and $A2AE contribute to the additive target, not directly to IAC steps. The downstream target and air-demand mappings are separate. RPM words have 5.12 counts/RPM. All clock values here are raw software ticks; synthetic timestamps are not measured execution periods.

## 2. Transmission-fluid temperature target floor

The raw TFT result $99CF feeds $03D398: copy to $A323, interpolate one of two signed tables $F308/$F32A into $A324, use first-valid initialization or filtered signed interpolation at $03D41A to update $A31A. Diagnostic faults select a fallback. This establishes the source of the word used at $02A93A; see [sensor diagnostics](qspi_sensors.md).

If ROM byte $148ED is nonzero clear $A29F; this donor byte is zero. Normalize the signed TFT word by adding 54 in a 16-bit word, then saturating its signed result into a byte. The latch has strict entry and inclusive retention:

| $9D63 state | Set if coordinate greater than | Remain set if coordinate at least |
| --- | ---: | ---: |
| 4 | $C2B6 = 207 | $C2B7 = 201 |
| Other | $C2B4 = 221 | $C2B5 = 214 |

The floor is $C2B8=3072 (600 RPM). These are firmware coordinates, not measurements of physical temperature. The replay covers signed extremes, equality and hysteresis. The downstream ramp contributes whichever is greater: the floor deficit or the ordinary summed target additions; a raised floor is not a fixed +600 RPM.

## 3. Low-system-voltage idle target

$99C7 is the same QSPI voltage-related code used by the [actuator voltage compensation](actuator_path.md); physical voltage calibration remains open. The new path has separate qualification and hysteresis:

- Require age $9A98 >= $C32A=800 and $98C9 nonzero to modify accumulator $A30A.
- Input code <= $C330=120 and accumulator below $C32E=3200: saturating add the current task elapsed word at pointer $CE86+10.
- Code >= $C331=127: saturating subtract task elapsed. Codes 121–126 hold the count.
- Count zero clears $A2B0; count 1–3199 retains an already-active nonzero offset; count >=3200 qualifies a new candidate.
- Index $A2B2 = clamp(floor((voltage_code-110)*256/5),0,1536). Both gear/park selector curves $C416/$C424 contain [512,307,205,205,205,205,205] at integer knots (100, ~60, ~40 RPM).
- To qualify the increase, compute base = clamp($A27E - prior $A2B0,0,7680). Map base and base + candidate to $C432 coordinates by subtracting 2560 and clipping to 0..3072. Its thirteen byte knots are [41,49,55,60,65,68,71,74,76,78,80,82,83]. If the nonnegative difference is >= $C32C=3, latch $A2B6 and apply the candidate.
- With the latch already set, the candidate changes the offset only if absolute difference is strictly greater than 128 (25 RPM). $A2B4 stores the second curve coordinate. Clear the latch when the eligible path has zero offset.
- On a selector transition, with age >=800 and active latch, reload the offset from the newly selected curve using the retained $A2B2, even if combined idle is currently false. $A298 mirrors the selector.

The curves indicate target changes calibrated to the voltage code and the expected gain in the second curve. Do not assign an alternator-output unit to $C432 without external evidence. 80 previously inactive cases in the replay activate, spanning 205, 307 and 512 raw RPM counts.

## 4. Fuel-trim-triggered idle target

$9D06 is independently identified by the [bank 2 Mode 01 PID path and two-bank feedback](transient_fuel.md) as the applied Bank 2 LTFT factor (Q11; unity 2048). At $02B0F0 the exact donor reads that word — not STFT or the IAC feedback integrator. If below unity and fuel mode $9D4A equals 2 or $9D76 is active, substitute 2048 for this comparison (the same floor seen in applied trim arithmetic).

Requirements: caller combined idle true, effective LTFT < $C332=1843 (approximately -10.01% fuel correction), ECT code > $C336=185. If any is false, clear $A2AE and refresh 16-bit timestamp $A2F4. Otherwise use $065850 to qualify modular elapsed >= $C334=3200; at elapsed greater than period the routine rebases stamp to now minus period, and at equality does not rewrite it. Before expiry retain the offset (normally zero after any failed qualification).

| $A28D selector | $A295 (OR of $9BC8/$9BCA) | ROM | Offset | RPM |
| ---: | ---: | --- | ---: | ---: |
| 0 | 0 | $C338 | 384 | 75 |
| 0 | 1 | $C33A | 384 | 75 |
| 1 | 0 | $C33C | 256 | 50 |
| 1 | 1 | $C33E | 128 | 25 |

The $A295 flag is the undelayed accessory request/output OR from $02A89A, not the delayed base-table selection $A296. This provides a real coupling between a sustained negative applied fuel trim and desired idle speed. It does not directly adjust commanded AFR, and does not prove the manufacturer's intended diagnostic motivation. The matrix includes equality at each threshold and timer wrap from 65000.

## 5. Two disabled stock offset families

The secondary startup pair $A2C6/C8 initializes from current ECT axis through 19-word curves $C358/$C37E when not running, mirrors the initial values into $A2BA/BC and sets $A2F6/FA to now. Both curves contain only zero. Hold $A29C is true when age <= $C34E=0, or a prior hold persists and VSS <= $C350=0 with TPS <= $C352=0. In running state, if either offset is nonzero and hold is false, clear both. When held, VSS > $C3A4=2048 or age strictly > $C354/$C356=48000 sets the relevant decay flags. Each flag enables its independent deadline, step $C3AA/$C3AC=26 and interval $C3A6/$C3A8=320. Test synthetic retained nonzero values separately from initialization.

The long-idle pair $A2C2/C4 is independent. Motion (VSS > $C3B6=2048 or TPS > $C3B8=5) accumulates $A2F0 by elapsed task ticks; strictly above 16*$C3B4=1600 clear $A2F2 and $A2F0. When motion absent clear only $A2F0. To increase $A2F2 requires idle and ECT <= $C3AF=74 AND ECT >= $C3AE=254. **The stock interval is empty**; the active branch never accumulates this counter under unmodified calibration, so the latch cannot naturally take its set path. Otherwise subtract elapsed with saturation. The conditional branch, statically, sets $A29B above 16*$C3B2=4800, clears the prior latch at or below 16*$C3B0=288000; the latter exceeds the 16-bit counter range. Both $C3BA/$C3E0 19-knot curves are identically zero.

Synthetic retained $A29B states exercise original instructions: stage 0 has independent rise clocks $A2E8/EC, step $C40E/$C410 and delay $C406/$C408; on reaching target directly assign the curve and set the hold clock $A2E0/E4 = now + 16*$C412/$C414. The selected bank moves stage to 1. In stage 1 track both curves directly, and selected hold expiry sets state 2 and both decay clocks $A2D8/DC to now. Stage 2 (or any other non-0/1 state with latch set), or latch false with retained nonzero offset, subtracts $C40A/$C40C=26 at due independent 320-tick clocks. Synthetic state proves these instructions with stock tables, **not** that a different calibration activates them. In particular, the positive rise branch with nonzero table values has only static evidence.

## 6. Shared command decode

$AED8 is a packed four-byte value populated through $055B04–$055B42. Its byte layout is mode, sign and big-endian magnitude. $02B2C2–$02B36A independently sets the target override/control fields:

| Input | $9D8A absolute-enable | $A2A0 absolute | $9D8C additive magnitude | $9D8B positive | $A28F |
| --- | ---: | --- | --- | ---: | --- |
| $B788.2 set | 1 | $A9F6 | 0 | 1 | retain |
| mode=1, sign=0 | 1 | magnitude | 0 | 1 | 0 |
| mode=1, sign nonzero | 0 | retain | 0 | 1 | 1 |
| mode=2 | 0 | retain | magnitude | sign==0 | 0 |
| other | 0 | retain | 0 | 1 | 0 |

The downstream $04CF9C uses these fields as previously verified. The decode is an internal shared-buffer interface; it does not establish a diagnostic service or an external command authorization path.

## 7. Learned airflow: reserve versus active base

The incremental worker at $045C26 is called at $047456 after feedback qualification and step generation. Positive RPM error means actual RPM above target. Two separate block causes write $9CED/$9CEE: underspeed/equal blocks when ECT code > $C03E=81 and active learned air $9916 exceeds $C040=16384 (unloaded) or $C042=22938 (loaded); overspeed blocks when absolute RPM error $994A > $C046=512 and zero-demand flag $98C7 is set. Either sets $98E3 and exits without moving the stores; an unblocked helper does not itself clear the historical $98E3.

The calculation uses nonnegative incremental magnitude $991C:

1. If underspeed and signed startup reserve $9952 is negative, increase toward zero; if overspeed and startup reserve is positive, decrease toward zero. **Discard any remainder** when that step crosses zero: do not update learned/multiplier on the same invocation.
2. Underspeed, nonzero step and $98EB or $98E4: put it into the separate nonnegative reserve $9922, saturate then cap at $BD0E=1638. Excess flows to normal learning when $98E4 alone is set; with $98EB set discard excess.
3. Overspeed, nonzero step: consume $9922 first; only remaining magnitude reduces the active learned word or multiplier.
4. Zero step, nonzero reserve and due $996C: take min($9922,$BD0C=33), subtract from reserve, advance clock by 32. The taken amount is incorporated positively into base or multiplier for **either** error sign (overspeed path negates the remainder before subtracting it). Thus a zero feedback increment is not necessarily a freeze of learning.
5. For positive increase, update $9918 if below $9924 or $9908 >= $990E; otherwise update active multiplier $9908. For the overspeed path with nonzero remainder, update multiplier if it is positive and tentative bounded $9918 minus remainder would be below $9924; otherwise update $9918. Bound the updated word to 0..32767.
6. If multiplier changes, mirror it to selector-specific memory ($990A for selector 1, $990C for selector 0) limited by $9912/$9914 respectively. **The active multiplier itself is not capped by this mirror limit.**

Normal parent selection and IAT transfer are covered in [idle memory](idle_memory.md). The new 6048 helper cases use synthetic bounded state and include gate, discard, overflow-to-base, delayed transfer, multiplier selection and signed startup reserve. They do not replace the parent feedback-admission logic.

## 8. Independent low-RPM reserve and moving bleed

The second stage in $047392 ($0474EC–$047612) follows the ordinary feedback/transfer. When $98C6 (has seen at/above target) and $98EC (closed throttle) are set, interpolate an ECT factor then multiply actual desired RPM $A27E by that factor and divide by 2048, producing threshold $98FC.

| Selector | Load | Factor curve | Step $994E |
| ---: | ---: | --- | ---: |
| 0 | 0 | $BE06 | $BE9E=655 |
| 0 | 1 | $BE2C | $BEA0=983 |
| 1 | 0 | $BE52 | $BEA2=640 |
| 1 | 1 | $BE78 | $BEA4=983 |

Otherwise threshold=0 (retain step). At due $9970, if actual RPM $9A94 < threshold, set $98EA, schedule now + $BEA6=80 (selector 0) or $BEA8=120 (selector 1), add step to reserve up to 1638, spill the excess into selected learned output, saturating to 32767. At due and not underspeed clear $98EA; before due retain. Publish selected output to $9916 and one of $BE66/$991A/$BE60/$98C4. The parent homing guard at $0473A2 instead resets $9970 and clears $98EA without the low-RPM increment; the replay here isolates the non-homing branch.

Reserve also disappears independent of learning when the vehicle moves. $05DC62 first publishes the piecewise VSS coordinate:

```
if VSS <= 1280: index = floor(2*VSS/5)
elif VSS <= 7680: index = floor(VSS/5)+256
else: index = min(2816, floor(VSS/10)+1024)
```

Then if VSS > $BBCE=512 and reserve is positive and due $996C, subtract up to 33 and write removed amount $9D1A, schedule now+32. If moving but not due or reserve zero, clear $9D1A. If VSS <=512, retain $9D1A unchanged. This is **different from the idle transfer path**, which moves the removed amount into another adaptive store. Both operate on the same $9922 and $996C; counting them as independent accumulated reserves would be incorrect.

## 9. Evidence

| Original-ROM replay | Rows |
| --- | ---: |
| [TFT floor](idle_adaptive_floor.csv) | 72 |
| [Voltage dwell and target](idle_adaptive_voltage.csv) | 4608 |
| [LTFT gate and timer](idle_adaptive_trim.csv) | 1152 |
| [Shared target decode](idle_adaptive_override.csv) | 144 |
| [Secondary startup offset](idle_adaptive_secondary.csv) | 1536 |
| [Long idle retained state](idle_adaptive_long_idle.csv) | 5760 |
| [Incremental reserve redistribution](idle_adaptive_redistribute.csv) | 6048 |
| [Low-RPM reserve](idle_adaptive_slow_reserve.csv) | 2304 |
| [Moving reserve bleed](idle_adaptive_bleed.csv) | 96 |
| **Total** | **21720** |

[Verifier](idle_adaptive.py), [tests](test_idle_adaptive.py):

```sh
export BLACKBOX_BIN=blackbox/private/BlackBox_512KiB_16263425.bin
python3 blackbox/idle_adaptive.py "$BLACKBOX_BIN"
python3 -m unittest discover -s blackbox -p test_idle_adaptive.py -v
```

These are bounded worker replays, not a closed-loop engine simulation. The [range and scheduler follow-up](idle_state.md) verifies important retained-state flag producers and a 564-round reset-to-running scenario with synthetic external input codes and real vectors/tasks. Real captured sensor inputs, physical voltage calibration and actual stepper/driver waveforms remain open. No conclusions about actual engine speed stability or vehicle-level behavior follow from the isolated cases alone. Keep 7427 and 7060 work separate.
