# Black Box commanded mixture, enrichment and deceleration recognition

**Scope:** exact 512 KiB OS 16263425 image, with the digest in [reference.json](reference.json). These are derived software results, not an injector-flow, AFR, ignition or vehicle test. All short RAM addresses refer to the $FFxxxx aperture. No ROM modification or live PCM write is involved.

The [air-charge reconstruction](airflow.md) established the next-reference air-charge prediction ($9B54), the fuel-normalization divisor ($9B8C) and the command scale ($B4AE). This pass follows the producers of the mixture word $9B8E and the separate deceleration request $9D49. It also identifies the stock fuel-enable fault that truncated the previous modeled boot.

## 1. The normalized mixture word

The periodic selector $048BF0 (called at $061F72 from the two-tick task path) produces $9B8E. The final divisor written at $048E30 is

```
fuel_divisor_9B8C = min(65535, floor(37632 * 4096 / mixture_9B8E))
base_fuel_9AFA = min(65535, floor(charge_9B54 * 5120 / fuel_divisor_9B8C))
```

The zero-ratio case gives divisor 65535. $9B8E uses a Q12 normalization (unity = $1000, or 4096): increasing it increases base fuel at fixed predicted air charge. This is consistent with commanded equivalence ratio (inverse lambda), but the actual fuel mass and stoichiometric conversion remain unverified. If interpreting unity as a 14.7:1 stoichiometric mixture, the conditional AFR equivalent would be 14.7 × 4096 / $9B8E, **not a measured AFR**.

Representative integer conversions before the later corrections:

| Mixture word | Normalized factor | Conditional AFR at 14.7 |
|---:|---:|---:|
| 3543 | 0.865 | 16.99 |
| 4096 | 1.000 | 14.70 |
| 4915 | 1.200 | 12.25 |
| 5627 | 1.374 | 10.70 |

The base table is not the final command. See the subsequent reference-driven and periodic updates.

## 2. Coolant-dependent setup and base table

$05F3DE (caller $06358A) interpolates eight independent unsigned curves using operational coolant byte $BE84 × 16 as a Q8 index. All 256 byte values are executed and the resulting RAM words are independently checked. Byte tables still publish words.

| ROM base | RAM result | Width | Role established by downstream use |
|---|---|---:|---|
| $B124 | $9B98 | word | Subsequent decay interval multiplier |
| $B162 | $9B96 | word | First decay interval |
| $B184 | $9B9A | word | Afterstart decay multiplier (Q11) |
| $B1A6 | $9B9E | word | Afterstart seed |
| $B232 | $9BA4 | byte | Reference-event delay before offset decay |
| $B244 | $9BAA | byte | Reference-event delay before offset application |
| $B1C8 | $9BA8 | word | Temporary offset seed |
| $B1EA | $9BAC | word | Mode-zero mixture lower bound |

$061800 returns the unsigned two-dimensional base table, ROM $B256 with 18-byte stride (nine nominal columns and 17 nominal coolant rows). For the donor $B255 = 1:

```
x = (clamp(MAP_9CA0, 0x1000, 0x5000) - 0x1000) / 8
y = ECT_BE84 * 16
base = word_grid(B256, stride=18, x, y)
```

The exact rounded interpolation is the existing $06536C model in [grids.py](grids.py). All 1,536 cases pair every ECT byte with six pressure inputs (including both clamps). With the alternate ROM selector $B255 = 0 the static path uses (0x4000 − min(0x4000,$9CA4)) / 8 instead; that option is not executed in this exact donor.

| ECT raw | Base at MAP $3000 | Afterstart seed | Temporary offset seed | Mode-0 minimum |
|---:|---:|---:|---:|---:|
| 0 | 5275 | 2867 | 1229 | 5627 |
| 128 | 4096 | 819 | 287 | 4096 |
| 255 | 4096 | 492 | 614 | 4096 |

All sampled base-grid columns are 4096 at ECT codes 128–255. ECT is an operational temperature value, not the QSPI raw ADC code. The earlier diagnostic mapping suggests code 128 is roughly 55 °C if that value is in the normal no-fallback temperature path. Do not use that interpretation to infer the bench sensor voltage.

## 3. Two distinct enrichment clocks

### Periodic afterstart decay ($05B9CE)

When not running ($9A96 = 0), seed $9B9C with $9B9E, reset $9B94 to zero and load $9B92 from $B3BE = 80. Do not assume this resets $9BA2: this isolated routine leaves that first/subsequent-interval flag alone.

When running, the usual (ECT ≥ $B3BA = 1) path uses $9B94 as an elapsed invocation counter. At lower ECT, $9D63 > 4 admits a decay evaluation only while $9B9C > $B3BC = 614; otherwise the $9B92 delay must first count down if $9D63 ≤ 4. Eligible evaluations use the following threshold:

- Before $9BA2 is set: threshold = $9B96.
- Afterwards: threshold = min(65535, floor(interp($B146, min($9B66,0x428F) × 256 / 0x051F) × $9B98 / 2048)).
- When $9B94 ≥ threshold, set $9BA2, clear $9B94, and replace $9B9C with floor($9B9C × $9B9A / 2048). Otherwise increment $9B94.

This is multiplicative decay of the *enrichment offset*, not decay of the entire commanded mixture. Both first and subsequent intervals, and counts just below, equal to and above their threshold, are tested.

### Reference-event offset ($05BE48, helper $062628)

The independent reference worker increments running event count $9B90 with unsigned saturation. Not running clears it, starts or increments a separate stopped-event counter $9BBE, and seeds $9BA6 from $9BA8 with $9BA3 = 1. The stopped counter uses $B3C4 = 2 at the running-to-stopped transition.

While running, once $9B90 ≥ $9BA4, the helper increments $9BA3 up to the calibrated threshold ($B3C0 = 8), then resets the counter to 1 and subtracts $B3C2 = 64 from $9BA6, saturating at zero. The application-delay threshold $9BAA is independent.

```
v = sat16(base_grid + afterstart_9B9C)
if running and ref_count_9B90 >= delay_9BAA:
    v = sat16(v + offset_9BA6) if ECT <= 254 else sat16(v - offset_9BA6)
if running and AF88:
    v = sat16(v + 451)
if mode_9D4A == 0:
    v = max(v, lower_bound_9BAC)
9BA0 = v
```

$B3B6 = 254 and $B3B8 = 451 supply the branch threshold and addend. The $AF88 producer is not yet fully named. The saturated offset decay, its reference-event threshold and the periodic afterstart decay are compared in 165 focused boundary cases. Twenty separate 161-step sequences exercise both workers across running/stopped transitions, two pressures and two mixture modes (3,220 calls per worker; 280 retained samples).

## 4. Mode selector and load-dependent ratio ramps

$0622D4, following $0411C0 at $03A6E6, assigns:

| Mode $9D4A | Required state |
|---:|---|
| 2 | Running and load-enrichment latch $A893 set |
| 1 | Otherwise TPS $9C9C > $A9FC = 4 or VSS $9A8E > $A9FE = 512 |
| 0 | Neither |

$B459 bit 7 mirrors mode zero. The first two conditions are not mutually exclusive unless evaluated in the actual order. $A893 is set at $04DF58 and cleared at $04E03C by the worker reached at $065438 → $04DE9C. Its static inputs include operating history, coolant, load and throttle/speed calibration; a complete timed replay and definitive name for the latch remain open. Mode 2 is consistent with a power-enrichment request.

$058DD8 builds the mode-2 ratio. If mode is not 2, reset the ramp and delay and copy previous $9B8E into both $9BB0 (baseline) and $9BAE. Otherwise:

```
t = TPS * 128 / 13
target = max(0, interp(C6A0,min(RPM,0x8000)/8) - interp(C6C2,t))
if delay_9BB4 == 0:
    delay_9BB4 = ROM[C6F6] = 4
    ramp_9BB2 = min(2048, ramp_9BB2 + interp(C6E0,t))
else:
    --delay_9BB4
9BAE = baseline_9BB0 + max(0,target-baseline_9BB0) * ramp_9BB2 / 2048
```

The optional correction at $058E6A–$058E94 is inactive in this calibration ($C6DA = 0). The other ramp is a separate high-load path, gated by $9D4B. Its producer $056F7A requires all of:

- RPM word > $AA00 = 13312 (about 2600 RPM).
- TPS byte > $AA03 = 230.
- ECT byte ≥ $AA04 = 161.
- Airflow word $9B66 > $AA06 = 9503.

When these remain true, the byte $A894 is reduced by the byte grid $AA08 (stride 10, indexed by bounded airflow and RPM), saturating at zero, and an invocation beginning at zero sets $9D4B. Failure clears the latch and increments the countdown up to $AA02 = 20. The 160-case replay covers each condition, equality, interior points and clamps. The subsequent ratio ramp in $048BF0 uses a 40-count reload ($B3CE), step 51 ($B3CC), and saturation at 2048, with RPM target curve $B3D0 and the previous non-high-load ratio as $9BB8 baseline. Its result is $9BB6.

## 5. Final mixture arbitration ($048BF0)

The selector runs the periodic decay and both ramps, then chooses the ratio:

1. If $9D76 is active, start from previous $9B8E at the onset of that state ($9BC6 marks active), take the maximum of the $B388 airflow lookup, $9BA0, applicable mode-2 ratio and applicable high-load ratio, and blend toward it by $B3C8 = 13/256. $9BC2 holds the blend state. The reason for the $9D76 request remains to be traced fully.
2. Otherwise if $AE64 = 4, use unity plus afterstart ($B3CA = 1 in donor), otherwise unity in the alternate calibration option.
3. Otherwise use $9BA0, max with mode-2 $9BAE if applicable (except previous $9BC1 = 4 selects $9BAE directly), and max with the high-load $9BB6 when applicable.
4. If $AE69 set, the $064720 helper calculates $A554 = sat16(4096 + trunc_toward_zero(signed16(low16($A942 × 4))/5)) and replaces the selected word. Exact external meaning of this control state is open.
5. Enforce minimum $B3B2 = 3543.
6. Add the independent temporary correction $9BC4 with saturation. If $98D0 and $98CC are clear and $9BA6 < $B22E = 295, load $9BC4 from ECT curve $B20C. If $98CC is set, subtract $B230 = 1 with saturation; otherwise clear it.
7. The previously verified $06384E helper precedes the final write at $048DF0. The present replay holds its optional override inactive. Under normal mode (not 2, not $9D76, not $9D4B), copy $AE64 into $9BC1. Compute the reciprocal divisor as in section 1.

The 864 complete parent calls check every stated branch family with 72 state combinations and 12 sequential steps, using synthetic operational RAM inputs. No external authentication data or authorization state is changed in these isolated, non-boot tests. These are arithmetic and state-transition tests, not assertions that every combination is a physically attainable engine operating condition.

## 6. Deceleration request (DFCO candidate)

$0411C0, called from $03A6E0, builds reason byte $9D44 and uses the previous $9D49 state to select hysteresis thresholds. The normal ($A872 = 0) branch is:

| Bit | Disqualifying condition |
|---:|---|
| 7 | $9D63 > 4 |
| 6 | TPS ≥ interpolated threshold, $AEF2 for entry or $AF00 for hold; index min(RPM/8, $0D00) |
| 5 | ECT ≤ 107 ($AEDE) |
| 4 | VSS ≤ 3840 entry / 3072 hold ($AEE0) |
| 3 | RPM ≤ 6656 entry / 4864 hold ($AEEC), approximately 1300 / 950 RPM |
| 2 | Positive RPM drop ≥ 640 ($AF0E), only with bit-6 TPS condition and $BB2E.4 clear |
| 1 | MAP ≥ 5939 entry / 6963 hold ($AEE8); suppressed if $AF90 bit 3 or 5 and prior $A880 set |
| 0 | Positive MAP increase ≥ 21504 ($AF10), subject to TPS, $BB2E.4 and $BB2F.1 gates |

$A888 and $A886 store MAP and RPM history. The alternate $A872 mode uses different TPS, ECT, MAP and RPM thresholds; both modes are independently checked. Raw VSS and MAP units are intentionally retained.

$9D4E mirrors bit 0 or 2; $9D46 also asserts for RPM ≤ 4096 (about 800 RPM) or $9D63 > 4 in this donor. Eligibility ($A880) is true only with $9D44 = 0, $9D46 clear and $BB2F.1, $BB2E.4, $BA8A.6 all clear.

- Not eligible: clear $9D49 and reload entry counter $A882 = 480.
- Eligible: both $A882 and $A884 must be zero to assert $9D49; otherwise clear it and subtract 2 from $A882, saturating.
- A falling $9D49 reloads $A884 = 800, then subtracts 2 on the same invocation (first stored 798); subsequent invocations decrement to zero.

The full sequence starts open throttle, closes throttle, observes the entry request on invocation 241 (zero-based count), opens throttle at 245, then closes and observes re-entry on invocation 645. Both isolated sequence and threshold matrix execute the factory routine. Invocation counts are not assumed to be wall-clock milliseconds.

$9D49 is a request, not by itself the final physical cut. $05CB66 consumes it, and the earlier [scale verification](airflow.md#4-base-fuel-normalization-and-command-gate) showed the separate $9A1E latch can take the scale to zero. The donor has $AF16 = 2048 and $AF1A = 0; at a normal scale of 2048, admission without the second latch leaves that scale unchanged. The additional control worker around $026970–$026CA2 follows $9D49 through state $9A2C, sets $9A1E at multiple signed-command thresholds and clears it in its recovery branches. The [spark-control follow-up](spark_control.md#final-spark-hierarchy-and-deceleration) verifies the signed-command producer, and [coordinated DFCO](idle_dfco.md) now checks the request → fuel scale (previous spark latch) → spark → air state order in 36 sequences. This is a selected-worker replay, not a full scheduler or physical fuel cutoff test.

## 7. Stock cold-boot inhibition: a different cause

$031978 is a periodic factory state machine reached at $05E4F4. The dispatch at $031B4A uses state $BEA7 and a 16-entry table at $234E6. Its diagnostic call indices $85, $86, $87 map through stock table entries $221E2, $221E6 and $221EA to P1626, P1630 and P1631 respectively (GM theft-deterrent/fuel-enable diagnostics). This is distinct from the deceleration path.

Three independent stock cold boots repeat the previous AirBoot peripheral stimuli without a modeled external theft-deterrent module or security-state injection. A write observer records changes, not just samples of RAM:

| Reference-event interval | Writer PC | RAM | Transition |
|---:|---|---|---|
| before reference input | $066B04 | $B4AE | 0 → 2048 |
| before reference input | $031B7A | $BEA7 | 0 → 12 |
| 13 | $031E9A | $ACE5 | 0 → 1 |
| 13 | $031B7A | $BEA7 | 12 → 4 |
| 15 | $05CB98 | $B4AE | 2048 → 0 |

The event number here labels the modeled reference plus its following scheduler advance; the previous [airflow_boot.csv](airflow_boot.csv) sampled *before* that advance, explaining its one-event-later observation. All three replicas give exactly these writes with the supply gate asserted in the VTD transitions. The modeled air charge, MAF and engine-running latch remain active. This resolves the cause of the bench simulation's command cutoff: the missing factory fuel-enable context, not an airflow or normal DFCO failure. It should not be used to diagnose the actual truck absent a fault scan and measured data. The stock behavior remains unchanged; no bypass, patch or simulated authorization is supplied.

## Reproduce and audit

[Verifier](fuel_control.py) and [tests](test_fuel_control.py) compare stock instructions to separate integer models. CSV snapshots:

| Report | Retained rows |
|---|---:|
| [Coolant and base grid](fuel_coolant.csv) | 1,536 |
| [Enrichment sequence snapshots](fuel_enrichment.csv) | 280 |
| [Decay boundaries](fuel_decay.csv) | 165 |
| [Mode](fuel_mode.csv) | 64 |
| [High-load gate](fuel_load.csv) | 160 |
| [Mixture selector](fuel_mixture.csv) | 864 |
| [Deceleration gates](fuel_dfco.csv) | 240 |
| [Full deceleration timing sequence](fuel_dfco_sequence.csv) | 650 |
| [Stock boot write changes](fuel_boot.csv) | 15 |

Total 3,974 retained rows (including 15 boot transitions) plus the unretained paired enrichment steps. In particular the 280 samples represent 6,440 worker calls. Each exact-image run verifies the digest and does not write to the image. Boot trials additionally compare the entire emulated ROM against the input bytes. These runs reuse the previous CPU32 table handler and Unicorn 2.1.4.

```sh
export BLACKBOX_BIN=blackbox/private/BlackBox_512KiB_16263425.bin
python3 blackbox/fuel_control.py "$BLACKBOX_BIN"
python3 -m unittest discover -s blackbox -p test_fuel_control.py -v
```

Generate fresh reports with --emit and a separate output directory. Next: transient fuel terms at $03FD1C/$05AC6C, oxygen-sensor correction and individual bank trims, the upstream mode-2 and $9D76 qualification, and control worker $026970's coordination with fuel scale (subsequently verified at selected worker boundaries in [idle_dfco.md](idle_dfco.md)). Physical hardware and per-cylinder timing remain separate investigation targets.

The [transient-fuel and oxygen-feedback follow-up](transient_fuel.md) resolves the two transient workers, upstream mixture-to-command arithmetic, ordinary bank trim correction and the mode-2/$9D76 floor on applied learned correction. The idle-specific oxygen worker, active rear learning, spark timing and the full coordination worker remain open.

The [spark-control follow-up](spark_control.md#final-spark-hierarchy-and-deceleration) resolves the $02693A dispatch of the DFCO request into spark state 2 and state 3 return/recovery. It verifies 11,520 sequential state-worker calls, retaining 3,096 snapshots; no physical timer cadence is assigned.
