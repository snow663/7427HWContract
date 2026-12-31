# Black Box fuel-film model, acceleration term and two-bank oxygen feedback

**Target:** original 512 KiB OS 16263425, exact SHA-256 in [reference.json](reference.json). No modified image or physical ECU write. RAM/peripheral addresses use the low 16 bits of the $FFxxxx aperture. All integer arithmetic is unsigned unless stated; Q11 unity = 2048. Signed control values are two's-complement 16-bit. This builds on the [air-charge predictor](airflow.md), [commanded mixture](fuel_control.md) and [per-channel command bank](engine_reference.md).

## 1. Two distinct transient fuel paths

The reference-event path at $02F0F4 computes base fuel from predicted charge $9B54 and mixture divisor $9B8C, then calls $03FD1C and $05AC6C separately with the same scaled base demand and channel index $AEC4. The returned value of the first routine is a corrected **complete demand**, not merely an additive enrichment. The second routine writes a separate additive term.

### 1.1 Eight-channel fuel-storage recurrence ($03FD1C)

This is structurally consistent with a manifold/port wall-wetting model: one calibrated fraction of the injected command is retained in a modeled inventory, another fraction of that inventory is released, and the incoming desired quantity is inverted to determine an actual command. It is not a throttle-only AE table.

Inputs to the three grids:

- MAP x = (clamp($9CA0,$1000,$5000) − $1000)/8, published as $9C84.
- Coolant y = $9C68, produced at $064EE0 from operational ECT $BE84 × 16; code 255 is explicitly assigned $1000, not $0FF0.
- Airflow factor $9C64 = interp_u16($B6D0,min($9B66,$3FF7) × 256 / $028F), verified via $064EB8.
- ROM $B884=1 chooses the word-grid release coefficient path; $B6CE=$B6CF=1 apply the airflow factor to both coefficients. The optional speed modifiers $B704/$B705 are zero in this donor. The alternate byte-grid/time-based path is static evidence only.

All three active grids have nine nominal word columns and 18-byte stride. Their ECT and MAP indices are Q8. $B730 is a separate ECT curve indexed with start-temperature $9C97 × 16; all 17 donor words equal 80. At first invocation, the routine loads its delay $9C70 and sets $9C72. While running-reference count $9B90 ≤ that delay or ≤ cylinder count ROM[$A9CA]=8, return demand unchanged. This is an event-count qualification, not a calibrated duration in seconds.

After qualification:

```
X = min(2048, grid(B4F2,x,y)*air_factor/2048)
C = max(1,2048-X)
R = grid(B886,x,y)*air_factor/2048
if not initialized[channel]:
    inventory[channel] = sat16(floor(floor(demand*X/2048)*2048/R))
    initialized[channel] = 1
R_eff = min(R, C*ROM[B4F0]/2048)
released = floor(R_eff * inventory[channel] / 2048)
command = sat16(floor(max(0,demand-released)*2048/C))
if command != 0:
    command = max(command,grid(B752,x,y),A790)
inventory[channel] = sat16(inventory[channel] - released + floor(command*X/2048))
return command
```

All ROM and RAM variables are in executable calculation order. The donor $B4F0=2048 makes the effective release limit equal to C. The command floor grid $B752 is uniformly 48; voltage-related minimum $A790 is separate. The independent model uses the numeric Q8 grid interpolator and keeps the floor out of the zero-command case.

| RAM | Width | Meaning |
|---|---:|---|
| $9C6C | word | Retained/deposited fraction X |
| $9C6E | word | Direct-delivery complement C |
| $9C90 | word | Unbounded release coefficient R |
| $9C6A | word | Effective release coefficient |
| $9C74 + 2 × channel | word | Inventory for each of eight command channels |
| $9C88 + channel | byte | Per-channel initialized flag |
| $9AF4 | word | Returned full compensated command |

The nonrunning/phase-invalid path $02F93A calls $064806, which clears the eight inventory initialization flags. It need not zero the inventory words immediately: on the next qualified visit the initial inventory overwrites them. In the fully qualified test, a 300→1200 demand increase produced a command of 1801 and inventory 1047; after later reduction to 100 demand, the command became zero because modeled release exceeded desired demand. These are word counts, not microseconds or measured fuel mass.

[Film trials](transient_film.csv) execute 120 ECT/airflow/MAP combinations, each with 11 steps including delay equality, first initialization, two different channels, increasing and decreasing demand, zero demand and saturated inputs. The exact private donor's active option branches are tested. Requests do not assert an impossible zero release denominator.

### 1.2 Positive-demand-change enrichment ($05AC6C)

This second path stores the previous scaled demand per channel at $9C54+2*i, initialized via byte $9C3C+i; prior supplementary term is at $9C44+2*i. The routine sets $9C38, enabling the subsequent gain decay at $06477C.

```
delta = clamp(current - previous, -32768, 32767)
# first invocation seeds previous=current
if delta < signed16(ROM[B4EE]):    # -82
    extra = 0
else:
    if delta < signed16(ROM[B4EC]):# +33
        delta = 0
    positive = sat16(max(0,delta*signed16(9C3A))/2048)
    extra = sat16(positive + floor(interp(B4A8,ECT*16)*previous_extra/2048))
previous = current
previous_extra = extra
```

$9C36 is the signed admitted delta and $9C34 the extra term. A negative delta below -82 clears the extra term; the range -82 through +32 clears the delta but retains the calibrated decay fraction of the prior extra. A positive change ≥33 generates a new contribution as well as the old contribution. $065E0C seeds gain $9C3A from ECT curve $B486; $06477C multiplies the existing gain by ECT decay curve $B4CA / 2048 while $9C38 is active. The exact later lifecycle/reset of the common $9C38 latch remains open. This is based on changes in calculated demand, not TPS alone.

The [delta matrix](transient_delta.csv) checks 240 combinations including first sample, ±thresholds, signed clamps, positive saturation, and gain initialization/hold/decay. The [normal command parent](transient_command.csv) compares 432 complete ($02F0F4→$02F2EE) cases to the independent film and delta models.

## 2. Bank order and command composition

The factory PID formatter identifies the bank ordering. PID $06 (Bank 1 short-term) reads $9B18 and PID $07 (Bank 1 long-term) reads $9D08. PID $08/$09 (Bank 2) read $9B16/$9D06. All four pids are actually executed against the seeded and calculated state in 144 bank tests. Independent upstream O2 sensor mapping was already established at $99BC for B1S1 and $99BB for B2S1.

| Internal index | OBD bank | Integrated short-term | Proportional correction (signed) | Applied long-term | Final multiplier |
|---|---|---|---|---|---|
| 0 | Bank 2 | $9B16 | $9B12 | $9D06 | $9B1E |
| 1 | Bank 1 | $9B18 | $9B14 | $9D08 | $9B20 |

The command parent at $02F16E:

```
common = sat16(film_corrected_demand_9AF4 + positive_delta_extra_9C34)
bank2_9AF6 = sat16(common * 9B1E / 2048)
bank1_9AF8 = sat16(common * 9B20 / 2048)
for each channel i:
    demand[i] = bank[ROM[B3DA+i]]
    if mode_9D4A == 0:
        demand[i] = sat16(demand[i] * ROM_word[B476+2*i] / 2048)
```

The ROM bank selector at $B3DA is `1 0 0 1 0 1 1 0`. Bank 1 uses channel indices 0,3,5,6 and Bank 2 uses 1,2,4,7. These are software command-channel numbers, **not cylinder numbers or firing order**. All eight individual trim calibration words $B476 are 2048 for this donor. Alternate nonunity trim calibrations were not written or tested.

The auxiliary $9AE2 demand at $02F28A is another distinct term. When reference-publication count $9B10 ≥ ROM[$B3F4]=10, donor option $B3E2=1 selects current bounded charge $9B52 (alternate is $9B50); compute base from the same divisor, scale by $B4AE and subtract the stored scaled base-history for the supplemental **target** channel, saturating at zero. The target follows the two real ROM selector arrays ($B3E4/$B3EC), not the current row directly. Prior [publication work](engine_reference.md) checks its separately saturated addition to the output register.

## 3. Factory oxygen feedback lifecycle

### 3.1 Upstream readiness and closed-loop admission

$060C08 loads a coolant-dependent startup wait from $AFF6 before running. Once running it counts $AE70 down by two per invocation and marks $AE68 when zero. $056E64 processes each upstream O2 channel. With voltage latch $9D51, after the startup wait:

- The acceptable voltage-window limits are two byte tables at $AFEE and $AFF2, selecting index 2 × (mode nonzero) + current ready flag.
- Outside the window, reload hold timer from $AFEC=1600 and increment the event counter. Inside the window, decrement hold timer by two, or clear readiness if the timer was already zero.
- For an unready channel, $B020=2 is the required event count to assert readiness; age counter $AE6A and timeout $B01E=160 reset attempts that did not qualify. Once already ready, clear the qualification count/age.
- $AE62 and $AE63 are the bank-specific ready latches. If voltage latch falls, the routine clears readiness/count/age/hold. The 96 readiness cases test the voltage-window transitions with both banks, entry/hold and ready/unready inputs; timeout and voltage failure are static leads.

The mode worker $04493E then tests running, O2 diagnostic status, high-load and $9D76 requests, mode-2 enrichment, both O2 readiness latches, mixture override and a command mode gate. The 392 complete parent cases exercise ordinary startup, coolant boundaries, missing readiness and individual local inhibitors. The actual donor normal path is:

| $AE64 | Normal interpretation |
|---:|---|
| 0 | Feedback not admitted |
| 1 | Special pre-delay state, ECT ≥ $B018=254 |
| 2 | Startup delay elapsed, ECT < $B019=1 |
| 3 | Delay elapsed, ECT between 1 and 128; $B01B=1 |
| 4 | Ordinary closed loop after delay and ECT ≥ $B01A=129 |

$B458 bit 2 is set for state 4. The special external mode/status input is not used in these experiments. States 1–3 are not equivalent to ordinary closed loop; they change proportional scaling and integrator gates. In the stock donor, state 4 can be inhibited by multiple distinct paths. Neither the isolated tests nor the cold-boot model claim successful closed-loop operation on a physical PCM.

### 3.2 Rear sensor conditioning and feedback into front sensors

$03A900 filters both rear O2 channels independently using $B030=1/256 on an unsigned Q8 representation of the raw byte. $ABDA/$ABDC are the filters; $ABD8/$ABD9 are their raw inputs. For the donor $B022=$B023=$B027=1, the two rear channels are enabled, with Bank 2 at $99BD and Bank 1 at $99BE; $B028=0 disables a separate clipping/reshaping option.

A nine-bin per-bank signed bias array lives at $BD58. The bin index $ABEC uses normalized airflow and ROM lookup $23B58. At ECT ≥ $B032=147, subtract the appropriate stored bias from the front raw byte ($99BB/$99BC), then bound 0–255 and publish $ABD6/$ABD7; below that temperature use the raw front bytes. The returned upstream feedback can therefore differ from the scan-tool's raw O2 voltage.

The [rear tests](transient_rear.csv) execute 60 cases including temperature equality, both bias signs, extremes and clamp, holding the rear learning admission inactive (state 0). They demonstrate filtering and application of a preexisting learned offset, not that this offset was learned in those trials. The rear updater at $03AA76–$03ACCA statically admits updating only after mode 4 and sensor/trim qualification ($0579F8/$062D02), then adjusts bias according to rear voltage thresholds and transitions within calibration limits ($B0BA/$B0DE); its full learning temporal phase remains open. The current bounds in the tested bin are -17 to +17; other bins need their own interpretation.

## 4. Upstream short-term proportional and integrated feedback

$02E80C runs from $061F78. The following describes the verified **non-idle** path with separate front channels, no special override and the active donor calibration. $9B2F identifies low pressure/low speed ($9CA0 < $AAB2 and $9A8E < $AAB4). The alternate idle-specific adjustment was not exercised in this complete-parent matrix. The [idle O2 follow-up](idle_oxygen.md) now independently verifies the low-pressure/low-speed branch, its RPM-error/change classification and 96 full-worker sequences.

1. Form $9B30 from airflow: interp($AAC0,min($9B66,$6666)×32/41) / 8. Per-bank O2 targets come from $ABAA and $ABBC. The inputs are corrected bytes $ABD6/7 (a separate shared-sensor selection can substitute $99BD).
2. Raw rich flag = (corrected byte × 256) > target. $9B28/$9B29 are raw flags; $9B26/$9B27 count transitions; $B458 bits 4/5 mirror the flags. Filter the signal toward corrected raw × 256 using the airflow-dependent coefficients $AC32/$AC44; store $9B42/$9B44. If previous bank feedback was disabled, start the filter at target. $9B4A/$9B4B store filtered richness, retaining state at exact equality. Error magnitudes are bounded to $6000 in $9B46/$9B48.
3. The proportional magnitude is min(4096, interp($AC06,$9B30) × interp($AC18,error/8) / 2048), scaled by $AC04=1638/2048 if $AE64 !=4. Negate when *raw* rich; store signed at $9B3E/$9B40.
4. Integral update period = interp($AB6C,$9B30) × interp($AB7E,error/8) / 2048. Timing counters $9B32/34 increase by two per invocation (restart from zero if previously disabled). When counter ≥ period and raw/filtered rich flags agree, clear counter and subtract 16 for rich or add 16 for lean; bound the integrated word to ROM[$ABA2]=1434 and [$ABA4]=3072. Both possible steps $AB9E/$ABA0 equal 16 in this donor.
5. Apply integrator re-centering gates. In particular opening the throttle edge with the proposed integrator below $AB6A=2048 recenters to unity. Other mode/ratio rules and high-vacuum gates are visible in $02EDF0–$02EE92 and corresponding Bank 1 code. The full normal-path sequence exercises the opening edge and state-2 recentering; the special override and low MAP/VSS branch are excluded.
6. Write candidate integrators $9B3A/$9B3C and call the cell selector and applied LTFT ramp. Then $0542FA updates the final bank values.

This is a proportional-plus-step-integral feedback controller, with airflow- and error-dependent gains/timing. The [full O2 worker matrix](transient_o2.csv) verifies 36 independent 100-invocation sequences, retaining 684 sampled rows. Example, with $AE64=4, airflow word 5000, corrected B2S1 held at 0 and B1S1 held at 255, invocation 49 produced:

| | B2 | B1 |
|---|---:|---:|
| Integrated STFT | 2176 | 1920 |
| Proportional term | +103 | −103 |
| Applied LTFT | 2000 | 2010 |
| Final multiplier | 2225 | 1783 |

The reversed inputs in later steps cause reversed correction; these are synthetic sensor signals, not a vehicle mixture measurement.

### Key diagnostic distinction

$0542FA forces integrated STFT to unity and proportional to zero when the feedback state is disabled or a per-bank inhibit applies. Otherwise it copies provisional integrator and proportional terms (the special selection/override branches are not tested here). It clamps their signed sum to 0–4096, stores $9B1A/$9B1C, and multiplies by selected LTFT / 2048 to produce $9B1E/$9B20.

**PID $06/$08 report the integrated term only.** The immediate proportional correction is not added to that diagnostic value. The reported byte is floor(integrator/16) bounded at 255. One byte count is 0.78125 percentage points relative to nominal 128; a 16-word step in the internal Q11 integral corresponds to one PID count. Thus logging the standard STFT PID alone does not expose the complete instantaneous fuel correction.

**Open loop does not automatically mean unity total correction.** When the upstream feedback state is 0, the bank helper sets STFT=2048 and P=0 but the applied LTFT is still multiplied into demand. During mode 2 or $9D76, applied LTFT below 2048 is floored to 2048; LTFT above unity is retained. The LTFT PIDs $07/$09 likewise report this floored value when applicable, not necessarily the stored cell or even the unbounded applied word. This is proven with the [bank matrix](transient_bank.csv), including deliberately different stored bank factors, signed corrections, open-loop reset and positive/negative LTFT.

## 5. Twenty learned fuel-trim cells per bank

The cells are interleaved pairs of words at $BC2E and $BC30: bank 2 = $BC2E+4×cell, bank 1 = $BC30+4×cell. $064F08 initializes all 40 words to unity, 2048. The selector $054BBE / $05C808 returns cell $9D0A.

For normal nonzero mode, the 16 cells are 4 MAP rows × 4 RPM columns, index = 4×MAP_row + RPM_col. Donor $AAA4=1 selects $9CA2 as the MAP input, distinct from the fast MAP $9CA0. Hysteretic boundaries:

| Axis | Three thresholds | Hysteresis |
|---|---|---:|
| MAP $9CA2 | 5530, 10240, 16384 | 512 |
| Speed $9A94 | 4608, 8192, 11264 (about 900, 1600, 2200 RPM) | 384 (~75 RPM) |

To move upward require input ≥ threshold + hysteresis; to move downward require input ≤ threshold − hysteresis, with signed word comparison for MAP as in the original. Internal MAP scale is left in raw counts. From previous special cell (≥16), ordinary selector starts at MAP row 3, RPM col 0 and iterates the boundaries.

With mode zero and $AAA2 bit7 set, the special cells are:

| Condition | $9BC8 clear | $9BC8 set |
|---|---:|---:|
| $9D63 > 4 | 17 | 16 |
| $9D63 ≤ 4 | 19 | 18 |

These are special low-demand mode cells; exact physical naming of the two input states remains open. Do not label them Park/Drive or A/C on/off without further evidence.

$05C808 increments residence counter $9D12 by two when the cell is unchanged and resets it on a change. $9D0E marks transitions between special cells; in the donor a changed TPS qualification edge or a special-to-special transition while both STFT words are below $AAA6=2048 sets the per-bank $9D10/11 feedback-reset requests, consumed by the bank helper when otherwise admitted.

### Long-term learning and applied-ratio smoothing

$062194 calls $05647E and then gates updates by $9D05 and residence counter. The normal admission requires state 4, running, $BB2F.1 clear, $9CA2 strictly between 4096 and 20480, $9CA4 >614, ECT strictly between 134 and 221, RPM <25600, residence ≥16, and no $AE69 override. Donor $84E4=0, so its optional extra condition is inactive. Actual update when residence reaches $AA7E=104: clear residence count and call $05CEB4. This proves why short-term correction can continue while long-term learning is held. The admission routine is replayed and the update dispatch condition is statically traced; no physical time is assigned.

The cell updater checks both STFT integrated deviation and the matching raw richness flag:

- Rich and integrated short-term < 2000: subtract 8 from current cell (minimum 1680).
- Lean and integrated short-term > 2096: add 8 (maximum 2560).
- Otherwise leave it unchanged.

Threshold $AA80/$AA82 = 48 from unity, step $AA8A = 8, bounds $AA86/$AA88 =1680, $AA84=2560. The [cell update cases](transient_learn.csv) verify both banks across all twenty cells and confirm that other cell words do not change. The update does not directly step the active LTFT.

$060250 moves the applied factors $9D06/$9D08 toward the selected cell by **+32 per invocation upward or -8 downward**, clamping at target. When not running, applied factors reset to unity (stored cells are separate). The active trim is therefore slewed rather than jumping at a cell crossing. There is a separate statically identified temperature-dependent cell bounding worker at $060478 and a special-cell recovery path at $0577E4; their full time-qualified behavior remains open.

## 6. Reproducibility

[Verifier](transient_fuel.py) and [tests](test_transient_fuel.py) use the same exact-donor CPU32 emulation and independent integer models.

| Report | Rows |
|---|---:|
| [Film compensation](transient_film.csv) | 1320 |
| [Demand delta](transient_delta.csv) | 240 |
| [Command parent](transient_command.csv) | 432 |
| [Cell selection](transient_cell.csv) | 720 |
| [Cell update and applied trim](transient_learn.csv) | 960 |
| [Learning admission](transient_admit.csv) | 23 |
| [Bank multiplier and PIDs](transient_bank.csv) | 144 |
| [Normal upstream feedback](transient_o2.csv) | 684 |
| [Rear filter and bias application](transient_rear.csv) | 60 |
| [Closed-loop admission](transient_loop.csv) | 392 |
| [O2 readiness](transient_ready.csv) | 96 |
| [Cold-boot normal command observations](transient_boot.csv) | 39 |

**5,110 retained records**, including 39 normal command-parent passes in three unmodified cold boots. The 684 upstream samples represent 3,600 full real-instruction O2-parent calls. The boot verifier inherits the previous reference-event, air-charge and final publication checks and observes new upstream calculations without forcing engine/authorization/feedback state. The stock no-message fuel-enable inhibition remains unchanged. Cold boot tests cover the pre-film-qualification phase, while isolated state tests exercise the complete active recurrence. No measured AFR or physical actuator timings are inferred from this model.

```sh
export BLACKBOX_BIN=blackbox/private/BlackBox_512KiB_16263425.bin
python3 blackbox/transient_fuel.py "$BLACKBOX_BIN"
python3 -m unittest discover -s blackbox -p test_transient_fuel.py -v
```

Use --emit with a fresh output directory to regenerate reports. The exact image is read-only. The most important remaining fuel investigations are the idle-specific O2 control path, special trim selection, dynamic rear-sensor learning and spark/DFCO coordination. Continue next through the base spark table, advance modifiers and actual timing-register writer; distinguish crank-reference assignment from physical cylinder numbering.

The [spark-control follow-up](spark_control.md) now resolves the ordinary advance tables, count-based retard and slow severity, DFCO spark recovery, and event-time timing register writes. Idle-specific oxygen and spark feedback remain open.

The [idle-control follow-up](idle_control.md) traces the desired-speed, spark-feedback and IAC-air paths separately. The [idle-specific oxygen adjustment at $02E80C](idle_oxygen.md) is now resolved for the exact donor: low-pressure/low-speed forces feedback axis zero, while extra RPM-dependent P/I gains/delays have no additional effect because of stock calibration. The normal airflow controller is not itself an O2-trim loop.

The [adaptive idle follow-up](idle_adaptive.md#4-fuel-trim-triggered-idle-target) verifies a separate path from applied Bank 2 LTFT $9D06 to an idle RPM increase at $02B0EA. This is a target-speed contributor, not an additional direct fuel correction.
