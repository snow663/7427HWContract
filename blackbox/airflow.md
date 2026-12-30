# Black Box airflow and base-fuel reconstruction

**Target:** exact OS 16263425 donor; [digest and manifest](reference.json). This is an instruction-level software reconstruction, not measured MAF, injector output or validation against the physical 16250279 board. RAM and peripheral addresses below use the low 16 bits of the $FFxxxx aperture. All arithmetic is integer unless explicitly labeled approximate.

## 1. MAF input is a captured frequency, not a QSPI ADC byte

$033DD0 calls $05F048 (capture snapshot) and $056D4E (frequency processing). The four external CS4 words $FF804C, $FF806C, $FF808C, $FF80AC form two captured pairs; $FF820C low byte is their coherence/status indicator. The CPU saves SR, masks interrupts, and reads the pairs in the following sequence.

- $804C -> $9CDA (A time/counter), $806C -> $9CDE (B time/counter).
- $808C -> $9CDC (A count), $80AC -> $9CE0 (B count).
- With $820C low byte $73 or $D6, directly read both count words. With $D5 or $D7, read the eligible word, wait for $D6 or $73 respectively, and reread the affected snapshot words. Other status sets $9CD6. These polling variants are static findings; the replay uses $73.
- The prior snapshot lives at $9CE4, $9CE6, $9CE8, $9CEA. The first-sample flag $9CE2 causes the processor to seed the history instead of calculating a frequency.
- Both counter deltas are unsigned word differences modulo 65536. If either count delta is zero, set $9CD6 and clear $9CD8/$9CD4. Otherwise choose A or B by time-word wrap and relative current time words. If the two time-word wrap flags differ, select the pair whose time word wrapped; otherwise choose A if B's current time is no greater than A's, B otherwise. The exact arithmetic is:

```
freq = low16(floor(delta_count * 84992 / delta_time))
index = (clamp(freq,1488,11216) - 1488) * 2
MAF_word = unsigned_q8_interpolate(ROM[$C440], index)
PID_10 = floor(MAF_word * 625 / 512)
```

$9CD8 holds the frequency result; $9CD4 holds the calibrated MAF word. The standard current-data PID $10 handler at $031046 independently verifies the MAF role and the scaling. PID $10 is in hundredths of g/s; thus $9CD4 has approximately 81.92 counts per g/s. Sample values from the verified capture sweep:

| Captured frequency word | MAF word | PID $10 | g/s |
|---:|---:|---:|---:|
| 1699 | 261 | 318 | 3.18 |
| 2549 | 624 | 761 | 7.61 |
| 5099 | 3507 | 4281 | 42.81 |
| 8499 | 15145 | 18487 | 184.87 |
| 11218 | 32768 | 40000 | 400.00 |

The output is bounded by the calibration's end values; a valid nonzero capture below 1488 gets the lower endpoint, not zero. Zero count delta produces the distinct invalid path. The factor 84992 is consistent with the previous period/tick inference, but external oscillator and capture signal pin assignments are unmeasured. A zero elapsed denominator and polling timeout are not tested.

## 2. Separate speed-density air-charge estimator

At $033DE4–$033E44, use fast MAP $9CA0, engine speed $9A94, and the IAT-temperature divisor $9C94:

```
x = (clamp(speed,0x0800,0x6800) >> 3) - 0x100
y = (clamp(MAP,0x1000,0x5000) >> 3) - 0x200
VE_candidate = word_grid(ROM[$800C], stride=26, x, y)
charge_SD_9B74 = floor(floor(VE_candidate * actual_MAP / 96) / $9C94)
```

There are 13 word columns and nine nominal pressure rows at $800C (grid axes are fixed-point RPM and pressure indices, not explicit axis arrays). The MAP used in multiplication is the original value, not the bounded table index. The independent unsigned rounded bilinear interpolation from [grids.py](grids.py) is checked against the CPU32 helper $06536C over the selected interior and boundary inputs.

The IAT divisor is established at $038A1C–$038A26 as $9C92 + $0136. Normal $9C92 comes from $A968, the IAT value independently tied to PID $0F; the fallback path uses stored/calibrated IAT. The units are consistent with an absolute temperature in approximately 4/3 counts per kelvin: the diagnostic raw-temperature conversion is roughly 0.75 × internal temperature − 40.5 °C, so 0.75 × (internal + 310) approximates kelvin. This is a derived scaling interpretation, not a sensor calibration measurement.

MAF-based reference-event charge at $033E7A/$033EEE/$033F26 is:

```
charge_MAF_9B50 = min(65535, floor(period_8082 * MAF_word_9CD4 * 12 / 10199))
```

With four crank-reference events per revolution, the speed and PID scalings imply approximately 8192 charge counts/g per event (0.122 mg/count); the physical event geometry remains unverified. Both estimates share compatible charge units. The inverse path at $03444C–$034486 yields $9B66 and $9B68 from selected and SD charge respectively:

```
min(32768, floor(floor(charge * 11049 / 13) / period))
```

Zero period gives zero for both. The forward and inverse arithmetic constants agree to their integer rounding. These airflow words are used by other fuel and control routines.

## 3. Hybrid prediction model

This is not simply switching between two airflow estimates. $04F06E selects one of 16 ordinary coefficient rows ($9B60=3..18) based on engine speed and fast MAP, with hysteresis. The calibration split thresholds are 5000, 11000, 18000 in internal RPM counts and three pressure thresholds per speed band at $845C onward; hysteresis offsets are 65 speed counts and 76 pressure counts. The special row guards for 1 and 2 have unreachable conditions for the stock thresholds ($844F=255 and $8450=0); their rows are zero. The normal initializer $05FB8C uses ROM[$844E]=6. Row 0 is not admitted as a normal model row. The row selector matrix checks initialization and transitions from each previous row 0–18, including exact thresholds and hysteresis boundaries.

The different grid helper at $062884 reads $80F6 with the same 26-byte stride:

```
x = (clamp(speed,0x0800,0x6800)>>3) - 0x100
y = (max(MAP,0x0C00)>>2) - 0x300
grid_9B62 = word_grid(ROM[$80F6],26,x,y)
grid_adjusted_9B58 = floor(grid_9B62 * learned_factor_9B5A / 2048)
```

The second helper has no explicit upper-pressure clamp. Do not extend the presumed grid dimensions beyond the executable lookup's known storage. At the maximum test arguments a zero fractional coordinate can still fetch a neighboring word with zero mathematical contribution.

$9B5E normally receives grid_adjusted × actual MAP / 96 / IAT divisor, or an interpolation between its previous value and the MAF estimate when the $9B6B steady/qualified latch is set ($847A=$0080 = half interpolation). The exact stability admission is partly static: $033F94–$0341A0 checks TPS, speed/age, successive MAP changes, counters, and a forced condition $9B77. The model and learning helper are verified, but not every time-history combination in this admission logic.

### Learned correction

$05FB8C initializes $9B5A from a 7-column grid at $849A using ECT and barometric-pressure indices ($064B60 and $065870); $05EF3C updates it when permitted:

```
target = min(4096, floor(floor(MAF_charge * IAT_divisor * 3 / 16) * 2048
                        / floor(MAP * grid_9B62 / 512)))
learned_next = clamp(rounded_interpolate(previous,target,16/256),1024,3072)
```

The target is essentially a normalized MAF-to-speed-density ratio. $9B77 holds the old value rather than applying this update; qualification low-MAP/reentry state is at $9B72. This establishes an adaptive multiplier on the model grid rather than just a fixed VE lookup table.

### Two-stage recurrence

Each coefficient row at $82D2 + 20 × $9B60 contains ten 16-bit values: first unsigned, eight signed, last unsigned. At $0341E2–$03438C the processor does:

```
prelim = clamp_u16(last_current + trunc_toward_zero(k0*(estimate-last_current)/32768))
bias = k1*MAF_charge_now + k2*MAF_charge_previous
     + k3*MAP_now + k4*MAP_previous + k5*MAP_two_events_ago
     + 128*(k6*TPS_now + k7*TPS_previous + k8*TPS_two_events_ago)
current   = clamp_u16((bias + k9*prelim)/32768)
predicted = clamp_u16((bias + k9*current)/32768)
```

The implementation uses 32-bit two's-complement arithmetic for the bias and saturates the positive or negative final word; the verifier explicitly models the feedback unsigned-product sign-bit guard. MAP operands in this recurrence are signed words, while MAF and TPS are unsigned. The first result ($9B6C) is the stored recurrent state and the second ($9B54) is the prospective command input. The CPU shifts old MAF, MAP and TPS histories at $034418–$03443C. This is a calibrated discrete-time predictor with multiple sensor histories and adaptive speed-density correction, not a simple weighted average.

### Barometric bound and fallback

$034390–$034418 calculates a charge bound with the second grid, barometric pressure $BE86 instead of MAP, the IAT divisor, and $8476/32768 (donor $8666, about 1.05). When $9B5A >= 2048 it also scales the limit up by that factor. The current value capped at the bound is stored $9B52; the predicted value is bounded at $9B54. The recurrent current $9B6C is not generally clipped to this bound. If the current or final bounded prediction is zero, all three are replaced by the $9B5E estimate, or $9B50 if the estimate is zero.

The parent also has directly verified bypass/recovery paths:

- $A74D bit 2: copy direct SD charge to $9B54/$9B6C/$9B52/$9B50, set $9B73.
- $BB33 bit 1 or $BB32 bit 4: copy MAF charge to the same words. With previous $9B73 set, interpolate the previous $9B78 and raw MAF charge using $84E0=26/256; otherwise use the raw MAF charge. Preserve $9B78 and set $9B73.
- On return from fallback, clear $9B73; call $05FB8C to seed the histories and learned correction, use SD for the three selected charge words and raw MAF for $9B50/$9B6E.

The exact diagnostic producers of these two bit flags are not admitted here. Do not assume that the $9B50 slot is always raw MAF when a bypass has overwritten it.

## 4. Base fuel normalization and command gate

$048BF0 builds a fuel-related multiplier, $9B8E. Its final helper $06384E reads control bytes/word $9D20–$9D23: mode 0 leaves the input alone, mode 1 replaces it, mode >1 adds or subtracts the stored word with saturation based on the second byte. $048E0E computes:

```
divisor_9B8C = min(65535, floor(ROM[$B3B4] * 4096 / $9B8E))
base_9AFA = min(65535, floor(charge_9B54 * 5120 / divisor_9B8C))
scaled_base = low16(floor(base_9AFA * $B4AE / 2048))
```

The first divisor is $FFFF if $9B8E is zero, and the second calculation produces $FFFF if $9B8C is zero. Donor $B3B4 is $9300 (=37632). The previous pass already verified individual publication after the transient and bank modifiers. The upstream generation of $9B8E (including enrichment, commanded mixture and mode gates) still needs a dedicated pass, so no physical AFR conversion is assigned to it yet.

$05CB66 is the supplier of the $B4AE command scale. It forces zero for $9D4F, $ACE5 with ROM[$F0BC] zero, $B441 bit 7, $BB30 bit 2, or ROM[$A9CC]=$FF. Otherwise it uses $0800 when not running, and in running state tests $9D49: selected decel branch interpolates toward zero with ROM[$AF14] and floor threshold $AF16, then uses $9A1E to clear; release uses the separate $AF18/$AF1A path. In this donor $AF16=$0800 and $AF1A=0, so the release branch returns directly to 2048. The 80-case isolated sweep covers the $9D4F inhibit, running state, $9D49/$9A1E and several seeded current values; not every outer gate was swept. Cold boots demonstrate the independent $ACE5 branch. Its actual state-generating logic at $0319AE–$032108 is the next trace, not a proven DFCO or theft label.

## 5. Evidence and reproduction

[airflow.py](airflow.py) uses the exact donor and independent integer reference functions. The isolated fallback replay stops at $0344B4 before the unrelated debug-buffer function. Full cold boots exercise the actual caller, return and scheduled work. All report values are derived; the source image remains unmodified and private.

| Report | Checks |
|---|---:|
| [Frequency capture and PID](airflow_capture.csv) | 20 |
| [Two grid lookups and SD](airflow_grids.csv) | 147 |
| [Predictor row selection](airflow_rows.csv) | 1,064 |
| [Prediction and barometric bound](airflow_predictor.csv) | 240 |
| [Adaptive factor](airflow_learning.csv) | 450 |
| [Override, fallback and recovery](airflow_fallback.csv) | 33 |
| [Command scalar](airflow_scale.csv) | 80 |
| [Fuel normalization](airflow_normalization.csv) | 108 |
| [Cold-boot events](airflow_boot.csv) | 54 |

Total: **2,142 isolated cases**, plus 54 reference events across three full cold boots. Each boot supplies synthetic fresh capture pairs at the capture routine entry, including periodic consumers, plus the existing modeled crank and QSPI sensor inputs; no internal MAF, running, learned or fueling RAM is forced. Capture counts per invocation are a synthetic stimulus, not a continuous hardware timebase. After the first capture has established history, the following stable values are recovered:

| Period | Counter rate word | Display MAF g/s | Model row | MAF charge |
|---:|---:|---:|---:|---:|
| 1000 | 2549 | 7.61 | 9 | 734 |
| 2000 | 1699 | 3.18 | 4 | 614 |
| 425 | 4999 | 40.57 | 12 | 1662 |

Across all three boots, all 54 recurrence evaluations and 39 running base calculations are compared with independent models; the inherited running publication checker also compares each ordered normal bank write. Commands are nonzero by reference six. At reference 16, the $ACE5 gate drives $B4AE to zero and clears commands even while MAF and computed charge remain nonzero. This is a factory state-machine effect in the synthetic environment, not evidence of actual fuel stoppage at a particular RPM or a diagnosis of the physical vehicle.

```sh
export BLACKBOX_BIN=blackbox/private/BlackBox_512KiB_16263425.bin
python3 -m pip install unicorn==2.1.4
python3 blackbox/airflow.py "$BLACKBOX_BIN"
python3 -m unittest discover -s blackbox -p test_airflow.py -v
```

Use --emit with a fresh directory to generate new evidence. No ECU live writes, programming or altered firmware are required.

## Next investigation

Follow $9B8E's commanded mixture and enrichment producers, $ACE5 admission through its state machine, $9D49/$9A1E decel gates, then $03FD1C/$05AC6C transient fuel terms and bank/individual trims. Continue to the spark path separately. The physical MAF input, CS4 chip and cylinder mapping require board-level evidence.

The [fuel-control follow-up](fuel_control.md) verifies $9B8E's Q12 mixture, base table, enrichment ramps and deceleration request. It also records the stock fuel-enable state-machine write causing the earlier no-message cold-boot cutoff. The distinct $9A1E coordination latch remains partly static.
