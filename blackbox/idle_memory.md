# Idle parking, coordinate resynchronization and four-mode airflow memory — OS 16263425

This follows [idle_control.md](idle_control.md) for the exact [reference image](reference.json), not a physical controller or any 7427/7060 derivative. Only original instructions were executed, with deliberately populated RAM and timer inputs. CPU outputs were compared to independently calculated expectations; no ROM bytes or calibration options were changed.

## The homing cycle occurs after key-off

The normal idle parent $02DE72 sets $9F93=1 at $02E716 after publishing the normal position. With the ignition/run-request latch $9D51 clear, it instead enters the branch at $02E71E, prepares $98CC/$A28D and calls **$058CE4**. This dispatches through the seven longwords at ROM $023A3E by $9F93. It is the shutdown parking state machine, not an unconditional key-on seek.

| State $9F93 | Entry PC | Operation |
|---:|---|---|
| 0 | $058CF8 | No state-machine action |
| 1 | $058CFC | Request closing/homing; if $98E3 is set, call $065BFE to seed tracked position from ROM $DE9C=400, clear $98E3 and reset the base/loaded-air defaults. Set state 2 and target zero. |
| 2 | $058D18 | Hold target zero while actual speed $9A94 is nonzero **or** the interrupt homing flag $9CF0 is set. When both clear, set state 3 and command 150. |
| 3 | $058D34 | Command 150. When tracked $BE7A reaches 150, set state 4 and deadline $9FE6 = now + 16 × ROM byte $BA31 (10): 160 time counts. |
| 4 | $058D62 | Hold target 150 while before deadline. At deadline, set state 5 and call $064D14 to compute the parking airflow and target. |
| 5 | $058D82 | Command $9FC6. At equality with tracked position, finish only if phase $9CEC is zero. Otherwise adjust the park target to align phase zero. |
| 6 | $058DD2 | Completed, no further state-machine action. |

The routine is separate from the IRQ that actually moves the position. State 5 modifies the target *for the next call*; it completes only after the IRQ reaches that new target. When there is room of at least 3 counts up to ROM word $BA66=310, it adds `4 - phase` to $9FC6; otherwise it subtracts phase with floor zero. That upper branch is tested by synthetic targets 308–310 and 400; ordinary donor park targets do not reach it without other state. Both state 0 and 6 were checked as no-ops of the state machine, not as unconditional inhibition of the movement IRQ.

### Homing IRQ and open-loop estimate

Application vector 66 calls $0500F2 (see [previous hardware boundary](idle_control.md#motor-command-and-hardware-boundary)). When $9CF0 is set, update $9CF1 modulo 4, skip motion when it becomes zero, and otherwise attempt a closing step. Respect the $9CFE lock until modulo-65536 elapsed time from $9D00 is at least 1037 counts. A closing step decrements $BE7A (floor zero) and decrements the phase modulo four; save timer $81E2 into $9D02 and set $9CFF. At position zero clear the homing flag. The motor output remains the two-bit Gray code on $FFC002 bits 3:2.

Thus the homing path attempts motion on **three of every four IRQ calls**, versus the normal one-step-per-admitted-IRQ movement. There is no measured end-stop signal in this worker: it decides completion from its **tracked** position. Seeding 400 before closing is a forced extended seek (not a measurement of the pintle's initial position). Neither mechanical direction polarity nor actual travel distance was measured.

48 deterministic shutdown sequences varied initial tracked position (0/32/173/400), starting phase (0/1/3), forced-seek flag and low/high barometric index. They paired each call to $058CE4 and $0500F2, checked state, target, tracked position, phase, deadline, direction locks, correction flags and latch bits at every call, including timer rollover. All reached state 6, phase zero and equality of target/position. 31,470 worker pairs were checked; 1,232 rows retained. The fixture's scheduler time and capture timer are generated independently, so iteration counts are not elapsed physical seconds.

## Parking airflow is barometric, not a coolant lookup

$060850 starts with BARO word $BE86 and forms the Q8 coordinate:

```
9906 = clamp(floor(BE86 / 4) - 3072, 0, 2304)
98FE = TBLU.W(BA68, 9906)   // air-demand multiplier, Q11
9902 = TBLU.W(BA7C, 9906)
9904 = TBLU.W(BA90, 9906)
9900 = TBLU.W(BAA4 if 98CC else BAB8, 9906)
```

$064D14 then interpolates ROM $BA32 at $9906 into **$BE6C**, the cranking/parking air word, and converts it through the already verified position curve $BA46 at `min(4096, BE6C/8)` into $9FC6.

| BARO word / Q8 coordinate | Park airflow $BE6C | Nominal unaligned steps $9FC6 |
|---|---:|---:|
| <= 12288 / 0 | 27853 | 252 |
| 16384 / 1024 | 26214 | 239 |
| >= 21504 / 2304 | 24576 | 229 |

These are raw scaling counts; physical pressure conversion is not assumed. The phase-aligned result may differ by a few steps. The ordinary inactive-engine parent previously shown selects $BE6C in its low-ECT arm; it does not necessarily command the park target for every cranking condition. The intake-air temperature offsets are separate: $05DF50 sets $992A from the nonlinear ECT axis, $992C to raw IAT ($9C92), and $9940=min(3072,IAT*16); ROM $BD28/$BD42 then provide $9FB6/$9FB8.

## Startup initialization and retention

$0425B8–$0425D4 determines $9D53 from retained signature and validation logic. Treat this as initialization/retention selection, **not coolant temperature or merely an ignition toggle**. At $0667A6–$0667D6 the fresh branch calls $061A7A, sets $98E3 for a later forced seek, clears retained flags and recomputes the park demand via $064D14. The retention branch calls $0613EE and clears $98E3.

$061A7A sets $BE68/$BE60 = ROM $BACE=5898 and $BE6A/$BE66 = ROM $BACC=5407. Add the respective IAT offsets $9FB6/$9FB8, cap at 32767, and publish the loaded-mode minimums $9FA6/$9FA8 and loaded values $98C4/$991A. Clear loaded-state previously-seen flags $9F9E/$9F9D.

On retention initialization, $0613EE increases $BE68 by BFD6=328 if $BE63 is set and $BE6A by BFD8=328 if $BE64 is set, caps each at 32767, clears the flags, and (BA20=1 in this donor) copies these minima to base words $BE60/$BE66. Clear the loaded-state seen flags. The flag producers and NVM persistence beyond this RAM boundary are not yet established.

At $0667D6 both branches set desired $BE78 = $9FC6 and call $064C10:
- If $9D53 is set, initialize tracked $BE7A to that target; otherwise leave its retained word alone.
- Clear phase $9CEC and publish phase zero to $FFC002, preserving other bits.
- Set initial rate word $98CE = BA24=80, FA24.0 clear, FA25=133, deadline $9964 = now + BA2C=8, FA22=0x0142.

The verified startup slice begins at $0667D6 with fresh or retained fixture state; it is not a whole-reset test of the upstream signature check.

## A separate coordinate correction (not an immediate physical step)

$05FFA6 executes after the main idle command. If $9CED (the previously mapped underspeed/air-limit flag) is set and deadline $9CF6 due, queue **−5** into $9CF4, set $9CF2 and advance deadline by $DEA0=800. Else if $9CEE and $9CFA due, queue **+5**. The first flag has priority even if its deadline is not due. If neither flag is set, reset both deadlines to now. The magnitude comes from ROM $DE9E=5.

When no inhibit or homing is active, the IRQ consumes $9CF2, saturates tracked position + signed $9CF4 to 0–400, clears $9CF2, and then proceeds to normal one-step position tracking based on the **new coordinate**. The correction itself changes no phase; the subsequent normal step can change it by one. This lets the controller reconcile its estimated position with commanded air even without a position sensor. Do not equate each five-count correction with five electrical step pulses. The retained cases exercise positive and negative corrections, bounds, opposite flags together and due/not-due paths.

## Four operating-mode learned air memories

The direct selector/helper **$04EB2C** runs before the incremental idle-air update and on the non-running branch. The two boolean selectors $98CC and $98C3 select one of four modes, $98D8 = $98CC + 2*$98C3. The names A/B below denote selector 1/0, not a confirmed Park/Drive signal or accessory identity. "Loaded" is a description of the additional learned/temperature-compensated branch selected by $98C3; the later [accessory-load replay](idle_transient.md#4-accessory-engagerelease-compensation-and-four-mode-memory) establishes its software origin in the $9BC8/$9BCA/$9BCB request/output/release combination, not a physical connector identity.

| $98D8 | $98CC | $98C3 | Selected learned $9918 | Minimum $9924 |
|---:|---:|---:|---|---|
| 0 | 0 | 0 | $BE66 | $BE6A |
| 1 | 1 | 0 | $BE60 | $BE68 |
| 2 | 0 | 1 | $991A | $9FA8 |
| 3 | 1 | 1 | $98C4 | $9FA6 |

Depending on $98CC, it also copies $990A/$990C into the active multiplier $9908 and $9912/$9914 into its active limit $990E. None of the four learned-air locations is a physical position command.

Entering loaded mode 3 or 2:
- If not already seen ($9F9E for A, $9F9D for B), record current IAT into $9FBE/$9FBF, copy the current ROM-derived IAT offset into both current and reference offset words, calculate loaded air = baseline + offset capped to 32767, and set loaded minimum and snapshot to the same value. Mode 3 also initializes signed accumulator $9FC0=0.
- On reentry with seen flag set, apply pending signed IAT transfer $9FBA/$9FBC to the loaded air and running offset ($9FAA/$9FAC) with 0–32767 saturation. Mode 3 additionally applies it to signed $9FC0 with signed saturation.
- Clear pending transfer and set seen. Mode 3 entry refreshes deadline $9FCA.
- Staying in the same loaded mode does not apply the pending transfer again. Unloaded mode merely selects its baseline and minimum.

The selector matrix exhaustively varies the four previous modes, both seen flags, both target selectors and five signed transfer values (including saturation edges). The test compares all 33 named working variables, not just the selected output. It does not invent values for the other memory writers.

### Learned IAT compensation and transfer across modes

$02D5D4–$02D808 keeps a separate IAT compensation history for each loaded mode. If $BB33.3 is set, reset both pending transfers, snapshots, reference IAT and current/reference offsets to the current calibration output; clear mode-A drift accumulator. If currently in mode 3 with air feedback admitted ($98D7), rebase A similarly and update deadline. The corresponding admitted mode 2 rebases B. This captures the current state rather than double-applying ambient-temperature compensation.

If mode 3 is active **without** air-feedback admission, incremental correction requires $9912=0, VSS > BD62=2560, $BB32.4 and $BB2E.7 clear and due deadline $9FCA. It advances deadline by BD60=160, calculates:

```
step = clamp(s16(9FB6 - 9FAA), -164, 164)  // BD5E
new  = clamp(saturate_s16(s16(9FC0) + step), -1966, +1966) // BD64
diff = saturate_s16(new - s16(9FC0))
9FC0 = new
9FAA = clamp(9FAE + new, 0, 32767)
98C4 = clamp(98C4 + diff, 0, 32767)
```

When mode A is not selected, calculate a pending transfer $9FBA only when the current IAT differs enough from stored $9FBE: saturate abs(difference)+54 to 255, compare strictly > BD5C=61 (thus difference >7 raw IAT counts). Transfer = reference offset + clamped new-minus-reference offset (±1966), minus current offset. Mode B outside mode 2 applies the same rule to $9FBC, $9FB0, $9FB8 and $9FAC. In this traced worker there is no symmetric live drift branch while in mode 2 without admission. The two loaded paths must not be flattened into one generic integrator.

## Verification

| Retained output | Rows |
|---|---:|
| [Barometric park and IAT curves](idle_memory_pressure.csv) | 480 |
| [Initialization defaults and phase](idle_memory_fresh.csv) | 144 |
| [Startup timer/retained memory](idle_memory_startup.csv) | 384 |
| [48 complete key-off state sequences](idle_memory_home.csv) | 1,232 |
| [Park alignment edges/inhibit](idle_memory_home_edges.csv) | 336 |
| [Coordinate correction](idle_memory_adjust.csv) | 840 |
| [Four-mode selection](idle_memory_select.csv) | 320 |
| [Mode/IAT compensation transfer](idle_memory_drift.csv) | 1,536 |
| **Total** | **5,272** |

[Verifier](idle_memory.py) and [tests](test_idle_memory.py) reuse the same immutable donor fixture. See the separate [idle O2 investigation](idle_oxygen.md) for fuel feedback. Run:

```sh
export BLACKBOX_BIN=blackbox/private/BlackBox_512KiB_16263425.bin
python3 blackbox/idle_memory.py "$BLACKBOX_BIN"
python3 -m unittest discover -s blackbox -p test_idle_memory.py -v
```

The subsequent [target and transients report](idle_transient.md) verifies the speed add/additive ramp, startup reserve, throttle follower and accessory pre-engage/release. The later [DFCO investigation](idle_dfco.md) verifies the separate $9932 state machine and its barometric gain, linking request, spark latch and fuel scale. The [adaptive idle follow-up](idle_adaptive.md) verifies the remaining target producers and incremental redistribution across $9922, startup reserve, learned base and multipliers. The [range and scheduler follow-up](idle_state.md) verifies important retained-state flag producers, cross-bank transition clamps and one reset-to-running scheduler scenario using synthetic external inputs. A true engine-dynamics model and bench validation remain open. No electrical or mechanical equivalence is claimed.
