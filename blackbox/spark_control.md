# Spark advance, knock response and timing command — OS 16263425

**Scope:** the exact donor in [reference.json](reference.json), not a physical PCM test. The verifier executes original CPU32 instructions on the existing read-only ROM fixture; isolated trials deliberately set working RAM and capture words, while full boots inject modeled peripheral inputs only. The CPU's CS4 words are validated, not the physical coil, distributor, sensor circuitry or electrical timing. All four-digit RAM/register addresses below use the short-address $FFxxxx aperture; ROM PCs and offsets have their own address space.

## Entry points and angle scale

| Path | Function | Evidence |
|---|---|---|
| $037866 → $03658C | 16-tick preparation: temperature axes, slow retard severity and other timing state | scheduler map, 256 axis cases, 7,200 severity calls |
| $0482BC → $0256D4 | 2-tick spark calculation parent | base/modifier stages, knock slice, normal limit and deceleration-state replay |
| $0575F4 → $042B76 | reference-event ignition command publisher | actual parent, ordered write replay, three full boots |
| $030FFE | Mode 01 PID $0E within formatter $0634C4 | 365 isolated values and each of 54 boot reference events |
| $042B92 → $059AF8 | reference-phase calculation and limit | 480 edge/period/latch cases |

PID $0E reads signed $9A10. The literal code adds seven if negative, shifts right by three, adds 128 and saturates to byte range. It therefore returns:

`PID = clamp(128 + trunc(angle_word / 8), 0, 255)`

The standard half-degree PID interpretation establishes **16 internal counts per crank degree**. For example, an internal word of 320 is +20°, −160 is −10°, and zero is 0°. The PID quantizes to 0.5°. This is the reported/requested angle, not an independent ignition measurement. The main tables use unsigned byte encoding `(byte − 120) / 2` degrees: 120 = 0°, 160 = +20°. The repeated signed clamps $FA60–$059F correspond to −90° through +89.9375°. These are code bounds, not recommendations or actual permitted engine advance.

## Main spark-table selection

$0256DC–$02578C prepares:

| RAM | Independent fixed-point index |
|---|---|
| $A1CA | min($0F00, RPM_word / 8) |
| $A1CE | min($0D00, $A1CA) |
| $A1CC | clamp($A1CA − $0100, 0, $0E00) |
| $A1B2 | clamp(MAP_word / 4 − $0300, 0, $1200) |

Integer divisions truncate. The internal speed scale has already been tied to PID $0C in [engine_reference.md](engine_reference.md); a main-axis increment of $0100 corresponds to 2,048 internal speed counts, about 400 RPM. A MAP grid increment is 1,024 internal pressure counts; see the [sensor](qspi_sensors.md) and [air-charge](airflow.md) analyses before assigning physical calibration axes.

**The two main tables are not a hot/cold coolant pair.** $0259C4–$025A08 implements a throttle latch: the donor thresholds $C934=4 and $C935=1 admit TPS code $9C9C <4 when previously clear, hold it at ≤5 if previously set, then require VSS $9A8E < $C9C8=$9600 for $9A7D. The latter chooses the grid:

| Table | Selector | X | Y |
|---|---|---|---|
| $CA1A | $9A7D=0 | $A1B2 | $A1CA |
| $CB5A | $9A7D=1 | $A1B2 | min($0F00, RPM_word/4) up to $1800 speed; thereafter min($0F00, RPM_word/8 + $0300) |

Both use the unsigned-byte grid helper $065588, 20-byte row stride, 19 active pressure columns, 16 speed rows (the final byte is outside the clamped active X). $025A6C–$025A78 subtracts 120 and multiplies by eight, storing $9A0A. The low-throttle table has extra resolution in the low-speed region. Calling it the **low-throttle/vehicle-speed branch** states the observed selection; the actual driver operating intent is inferred. In particular, ECT does not select this pair.

## Additive corrections

$0366D4–$036758 prepares an initial ECT index $A18C=$9C97×16, linear live ECT index $9A3A=$BE84×16, and nonlinear live ECT index $9A3C. The latter is `clamp(16×(ECT−17),0,4096)` up to ECT 177, and `clamp(2560+32×(ECT−177),0,4096)` thereafter. All 256 raw live ECT codes and complementary initial codes match.

| Destination | ROM table(s) | Input / gate |
|---|---|---|
| $9A0A | CA1A / CB5A | base spark above |
| $A1AE | CC9A / CE10, stride 22 | operational ECT axis $9A3C; X is TPS word $9CA4 /4 below or at ECT $C936=129, fast MAP /4 above; clamp $1500; $9A7D selects table |
| $A1B4 | D178 (byte grid, stride 14), D30E (signed word grid, stride 28) | RPM/IAT code gives signed angle term, multiplied by pressure/RPM factor then truncated /2048; $AF89 disables the first term |
| $A1C0 | D01C (byte grid, stride 16), DDC2 (word curve) | mode 2 or $9D76; ratio $9B8E over $0CCD..$18CD, RPM and MAP; signed byte-offset term scaled by MAP factor /2048 and re-encoded/limited before ×8 |
| $A1C2 | D10C | secondary mode $9D4B, RPM curve; zero in the donor's tested cells |
| $9A2A | D11C, stride 4 | barometric pressure $BE86 and TPS; bounded indices |
| $9A14 | CF86 with D01A/D016/D018, etc. | optional $AFF5-dependent correction; static trace, not admitted to paired model |
| $A1A0 | DCE8/DD52 + DD2C/DD96 | optional $A291/$A290-dependent correction; static trace only |
| $9A3E | D938/D9B2 and $9A40 | initial/start-related timing history; producer traced, not exhaustively paired |
| $9A18 | worker near $036B28 | separate adaptive positive timing word; not the knock severity index |

$025EC8 starts the addition with the base, temperature and IAT terms. $025FDE–$025FFC completes the signed-word sum including $9A3E, $9A18, $9A14, $A1C0, $A1C2, $9A2A and $A1A0. The resulting **unclamped subtotal is $9A66**. The 800 paired cases run the stock parent from $0256D4 to $026000, checking the table terms and sum with optional corrections disabled and a seeded positive adaptive term. Their inputs exercise both main maps, all ordinary correction gates, fractional indices, bound cases and signed additions. They do not equate the seeded adaptive term to a learned value in normal engine operation.

The later part of the parent adds the $9A1A correction (conditional feedback based around $A286), producing $9A44. Optional $04EEB0 is disabled by donor byte $148ED=0. $0263B0–$0263D4 limits the result to $9A72, or $C96E if $9D4C is set, producing $9A46. These intermediate optional and idle-specific feedback stages were not covered by this full isolated additive reference. The [idle follow-up](idle_control.md#parallel-idle-spark-feedback) now independently verifies $9A6D admission and the signed $9A1A correction over 2,952 retained cases.

## The counter-driven retard path

The control path is distinct from the raw QSPI $99CA knock-monitor diagnostic signal in [qspi_sensors.md](qspi_sensors.md). At $02653E–$026552 the CPU reads **CS4 $8070**, subtracts the prior $A150 word, accumulates the modulo-65536 difference into $9A64, and updates $A150. The subsequent signed correction is consistent with knock-event retard. The actual input pin, external comparator/frequency filtering and whether every increment represents a qualified knock event have not been measured.

Admission at $0263D4:
- $9A0C must be zero; either $9C98 ≥ $C93A=187 or operational ECT ≥ $C937=134.
- $9A7D suppresses the count-driven path in this donor because $C955=0.
- Inactive branch refreshes $A150 from $8070 and clears $9A1C and $A14E; a separate $9A2E correction decays by eight if its hold is zero.

The active branch at $02640C first manages a decay timer $9A7A/$9A7B based on old retard, RPM curve $D89C, ECT curve $DC32/$800 and a max 80 calls. The slower severity contribution $A14E is:

`trunc(trunc(D9BC(MAP) × signed D9F8[severity] / 2048) × D9DE(RPM) / 2048)`

The immediate retard $9A1C increases when the counter delta is nonzero: first scale the count by $D64E(RPM), multiply by 15 and divide by $27D7; clamp that contribution to 1439, scale it by $DC10(ECT)/2048, then add it to the retained retard. Otherwise $D8AC(RPM) supplies the decay multiplier when armed. $BB30.1 selects the donor fallback $C93C. The max-retard grid $D65E uses pressure and RPM, scaled by ECT curve $DCA2 or $DCC4 depending on mixture/secondary-mode qualifications. $A199 indicates a count in the active pass. $9A64 is cleared at $0266B0. The resulting correction before normal floors is:

`clamp($9A46 − $9A1C − $A14E − $9A2E, −1440, 1439)`

The 1,296 cases compare exact retard, severity contribution, countdown/armed state, count mirror, qualification, and corrected angle, including wrapping counters, inactive gate and fallback. The stock max-retard tables constrain the tested immediate values to 64 (4°) or less in these specific cases; this is not a global maximum across all calibrations or conditions.

### Slow severity learning

$0367AC–$03688E uses operational ECT >147 and MAP >12970; the activity check runs when a divider reaches zero. With running true, the worker:
- On positive retard and no $BB30.1, accumulates $9A1C/16 into $A1AA (saturating), compares against donor threshold 4, and increments $A1A8 to at most 16. At the cap the accumulator is held at the threshold.
- With no admitted retard, decrements accumulator by 2; when it reaches zero, drops severity by one and resets accumulator to 4 if severity was nonzero.
- Reloads $A1B8 to 9 between eligible updates. A stopped engine decreases severity each invocation and clears the divider.

7,200 consecutive worker calls across 18 sequences independently reproduce severity, accumulator and divider, including entry thresholds, highest index 16, recovery and stopping. It is a state/knock-history learner, not a measured octane result or persistent-memory retention claim.

## Final spark hierarchy and deceleration

When the previous spark state is 0 or 1, $026758–$02680A applies in order:
1. MAP/RPM lower-bound byte grid $DA1A, converted to signed angle $A1E2.
2. Subtract $A414 (producer not yet established), clamp to signed angle range.
3. Apply a second floor $A1E4 = clamp(signed $DA92 + $9A38), where $DA92 = −160. $9A0F reports selection of that floor.
4. Publish $9A80; the optional slew stage writes the regular target $A1C4.

The 810 normal-limit cases replay through $026D88 with the donor $9BC8=1 slew bypass, normal selection and enabled/disabled output. $9A52 is the mode-adjusted target; $9A42 is the scheduled advance after the second slew/limiter stage. With $9A16 clear, the parent zeros $9A52 and $9A10, and ordinary processing reaches zero $9A42. The optional $A14C/$A14D stages and their complete qualifying state require further work.

$02693A connects the prior documented DFCO request $9D49 directly to ignition. The dispatch also handles $9D4C and $B441.7; $9A2C is the state:

| State | Behavior |
|---|---|
| 0 | regular target $A1C4, clear floor latch |
| 1 | return toward normal with ECT curve/time threshold ($C846/$C868) or donor step $C9EE/$C9E6 |
| 2 | deceleration request, retain/accumulate $A194 retard (16 counts = 1° per qualifying step); donor floor −160, optional immediate zero target $C94E |
| 3 | return/recovery when deceleration drops; begin from previous command and remove accumulated retard by donor steps 12 or 48 counts depending on $9A5C; rejoin regular target |

$9A56/$A190 accumulate and compare a time/count quantity with $C950=0; greater-than versus greater-or-equal comparisons matter. A nonzero $9D46 clears the recovery. Exact-donor $C954=0 and $148ED=0 are enforced by the model. 72 sequences ×160 calls (11,520 total) compare all 11 state fields at each call; 3,096 retained snapshots show progressive retard, −10° latch where reached, the distinct immediate-zero branch, stepped advance recovery, and state 1 initialization. No elapsed milliseconds are assumed from this synthetic time variable. The later [DFCO coordination investigation](idle_dfco.md) reproduces the handoff from $9D49 through spark-side $9A1E, the next fuel-scale update and subsequent signed air-state sequence in static two-tick job order.

## Phase capture and event-time publication

$0575D0 is the same reference-event worker identified in [engine_reference.md](engine_reference.md). It samples bit 7 of CS4 $80D6 into $9D7E and calls the reference/fast-input processors before $0575F4 invokes $042B76.

$059AF8 follows the falling transition of $9D7E relative to $9A70, strictly between internal speed $1400 and $3C00. On an admitted edge with nonzero period, $9A36 is min(2048, (($81F2−$806E) mod 65536)×2048/$8082). A first accepted edge ($9A26=0) sets the latch, calculates $9A34 = $9A36×$9A50/2048, offset $9A38 = $9A34−$9A4C, and $9A72 = clamp(offset+$C9B2). A later edge updates fraction but retains latched angle/limit; no edge before latching yields a donor fallback limit of 816 (51°). $0366A4–$0366C8 statically ties the phase-span/midpoint constants to the cylinder-count configuration: 90° and 45° for eight cylinders, 120° and 60° for six. The falling-edge relationship and 480 boundary trials support a reference-phase/distributor synchronization interpretation, but do **not** identify the actual board signal as a crank/cam/distributor lead.

### Timing arithmetic

$042BA8 copies the most recent $9A42 to $9A10; the event-time optional add/replace inputs are applied before output conversion. Then the threshold interpolated from $C9D0 on operational ECT determines $9A16 from qualification counter $9A7C (saturates at 16 above RPM word $C9E4=$0700, conditionally clears below $C9E2=$0480). This proves the scheduled calculation and per-reference publication are separate operations.

For the eight-cylinder donor:
- `predicted_period = clamp(period + trunc((period−previous_period)×1352/2048),0,65535)`, $9A20. $A1C6 retains the current period for the next event.
- `phase_duration = floor(predicted_period×171/256)`, $9A78.
- `scale = trunc(4×(960 − angle_word + signed C9CA)/15)` (donor C9CA=0), with the actual signed word and unsigned multiplication rules in the verifier.
- `delay = max(0, floor(scale×phase_duration/256) − 8)`, $9A68, for the normal positive-scale domain. The instruction sequence retains the low word of the product before subtracting $C9F2=8.
- For fixed period and reasonable angles this gives roughly (60°−advance)/90° of a reference period, less the donor correction of eight timer counts. That supports interpretation as timing relative to a reference; it is not a physical TDC or coil-output measurement.

For example at stable period=1000 and angle=320 (20°), the integer phase duration is 667, scale=170, delay=floor(170×667/256)−8=434. The modeled source $81F2 is added to the delay for the absolute timer candidate. A different value of the previous period changes the result before the angle scaling.

### Dwell-like interval calculation

$0258FA–$025996 uses raw voltage candidate $99C7. When $99C7≤17 the correction is 1664; otherwise `max(0,floor(0x81B0/(code−17))−272)`. Add the speed curve $DA94 indexed by min(RPM_word,$7800)/2 and $9A60; saturate at 1664 to obtain $9A5E when $9A7E=0. An optional gain from $063D6E is applied when $9A7E is nonzero (not paired here). $9A74 is the separate lower-speed curve $C9BA indexed by min($A1CA,$0600). Both are used in the subsequent timing output (larger of the two subtracted from the event target); this supports dwell-like interval interpretation, not a measured coil-charge time. All 256 voltage codes ×6 speeds pass with multiple added interval values and saturation.

### CPU-side hardware command map

All are word writes into the same [CS4 aperture](actuator_path.md#cpu-side-peripheral-selection) as the verified injector bank, not SCI or QSPI transfers. These are **CPU register offsets**, not package pins.

| CS4 address | Writer(s) | Role established by the execution |
|---|---|---|
| $803C | 042D42 | interval floor $9A74 |
| $801E | 042D4C | constant $C9B8 = 51 |
| $801C | 042D5C / 042D64 | voltage/speed interval $9A5E |
| $8042 | 042C26 / 042D6E / 042DEA | absolute timing target or $81BC restore |
| $81F4 | 042D8E / 042DB0 | capture-origin write or earlier interval edge candidate |
| $819E | 042E00 | phase delay/predicted-period fractional byte carried in a word |
| $8040 | 042DC4 / 042E06 / 042E26 / 042E3C | selected control word (1, 3, 5, 0 respectively) |
| $8072 | 042E6E | $81F0 + predicted phase duration |
| $8074 / $8076 / $807A / $807C / $8078 | 042E72 / 76 / 7A / 7E / 82 | $A1DE / $A1E0 / $A1A4 / $A180 / ROM $C966 |

$9A6C selects output substate; $9A16, $9D47 and $BA62.6 qualify the state transition; $9A63 selects the low-speed/control branch. The exact order, including repeated $8042 in state 3, is retained in the CSV, not flattened to its final value. 960 isolated complete-parent cases include changing reference periods, output-state gates, threshold/counter cases and stock internal angle adjustments. They verify the 11 RAM results and every CS4 write in order. These words and capture inputs are not a complete ASIC register map.

## Whole-chain replay

Three independent resets reach the factory running latch through the previous modeled TPU/reference and QSPI inputs. They verify 18 periodic base lookups and 18 event publishers per boot, including each event's actual PID formatter in a second RAM copy. The following are event 18 snapshot values, not physical engine measurements:

| Reference period | Display RPM (previous PID $0C model) | Base angle | Regular target | Published angle | Delay counts |
|---:|---:|---:|---:|---:|---:|
| 1000 | 1274.75 | 25.5° | 18° | 4° | 612 |
| 2000 | 637.25 | 21° | 14° | 4° | 1233 |
| 425 | 2999.50 | 36° | 29° | 4° | 255 |

In this boot stimulus the stock state remains on the mode-1 approach to the regular target, so its actual PID is lower than the base table or regular request. This is not a discovered vehicle fault. The fixture does not supply real cam/knock/ignition hardware or a faithful crank clock; physical synchronization, dwell, output transistor and unit conversion beyond the PID remain unverified. The exact ROM is compared byte-for-byte at the end of each boot.

## Evidence and reproduction

| Snapshot | Rows |
|---|---:|
| [Timing PID](spark_pid.csv) | 365 |
| [ECT indices](spark_indices.csv) | 256 |
| [Base and additive terms](spark_base.csv) | 800 |
| [Immediate and learned retard](spark_knock.csv) | 1,296 |
| [Slow severity](spark_severity.csv) | 792 |
| [Normal limiting](spark_limits.csv) | 810 |
| [Output order and angle](spark_timing.csv) | 960 |
| [Phase capture](spark_phase.csv) | 480 |
| [Deceleration sequences](spark_decel.csv) | 3,096 |
| [Interval/voltage](spark_dwell.csv) | 1,536 |
| [Reference-event boot](spark_boot.csv) | 54 |
| **Total** | **10,445** |

The [verifier](spark_control.py) checks the exact digest, models the arithmetic independently of Unicorn's CPU32 table instruction handler and does not modify the source image. [Tests](test_spark_control.py) include both static snapshot assertions and exact replay. In addition to the retained rows, there are 7,200 paired slow-severity calls and 11,520 paired deceleration calls, with only the indicated samples retained.

```sh
export BLACKBOX_BIN=blackbox/private/BlackBox_512KiB_16263425.bin
python3 -m pip install unicorn==2.1.4
python3 blackbox/spark_control.py "$BLACKBOX_BIN"
python3 -m unittest discover -s blackbox -p test_spark_control.py -v
```

Use --emit with a new directory for fresh reports. The [idle follow-up](idle_control.md) now traces the target and two feedback paths through the IAC output. The [idle O2](idle_oxygen.md) follow-up now verifies the stock calibration's idle classification and [idle memory](idle_memory.md) traces parking and airflow-mode selection. Next: remaining idle-air learning redistribution, the unassigned $A414 producer, and actual cam/reference input correlation and hardware output mapping. The scope remains Black Box OS 16263425, separate from the 7427/7060 mappings.
