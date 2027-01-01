# Idle speed, idle spark, air demand and IAC movement — OS 16263425

**Scope:** exact [reference donor](reference.json). The original ROM is read-only. All trials below use isolated original CPU32 workers or bounded instruction ranges with deliberately supplied RAM/register state. The reference arithmetic is separate from the CPU32 table-instruction emulator. No physical PCM, motor, load or timer frequency was measured. Four-digit variables are in the short-address $FFxxxx space; four-digit ROM table addresses are zero-extended file offsets.

## What the idle loop actually controls

```
ECT, start ECT, VSS, operating flags
  -> base target A2A2 + selected start offset A2CE + A284 + A28A
  -> desired RPM A27E
actual RPM 9A94 - A27E -> signed error A286
  +-> spark eligibility -> signed idle spark 9A1A -> spark subtotal 9A44
  +-> idle-air eligibility, signed proportional term 994C,
      incremental learned-air terms and independent air additions
      -> subtotal 9926 -> total 992E -> selected demand 98CA
      -> ROM BA46 curve -> position BE78
      -> periodic interrupt: tracked position BE7A, phase 9CEC
      -> external latch FFC002 bits 2:3
```

This is **not a direct RPM-error-to-IAC-step lookup**. Air demand (a calibrated internal quantity) is calculated first; the position curve linearizes the command. Offset, sign, gating and saturation matter at each stage. Spark feedback is a parallel controller, not a substitute for IAC air.

## Desired RPM

| PC / variable | Role |
|---|---|
| $02D4F2 → $02A806 | Scheduled target preparation |
| $A2A4, $A2A6 | Nonlinear coolant and start-coolant Q8 axes |
| $A2A8 | min(1536, VSS/5) |
| $A28D | Selected operating branch (copied from $98CC in the idle parent) |
| $A294/$A295/$A296 | State, input OR, active delayed state |
| $A2AC/$A2AA | Cold ECT/IAT latch and extra target term |
| $A2A2 | Base target |
| $A28E/$A2CA/$A2CC | Startup hold qualification and two decaying offsets |
| $04CF9C | Target aggregation |
| $A27E/$A286 | Desired speed / signed measured-minus-desired speed |

The coolant axes both use `min(4608, 16*T if T <= 176 else 32*T - 2816)`. Raw sensor codes are not degrees. See [engine speed scale](engine_reference.md): approximately 5.12 internal counts per RPM.

The two upstream flags $9BC8 and $9BCA enter a four-state machine. From state 0/1 a set flag starts state 2 for $C2BC=320 scheduler time units; when due, state 3 starts and remains while the flag is set. In state 3 the deadline is refreshed with $C2BE=9600. After both flags clear and the hold expires, state 1 applies a ramp of $C2C0=3 counts per call until the base reaches the current selected curve, then clears to state 0. Clearing the flags during state 2 returns directly to 0. A2D4 and A2D0 are the deadlines. The capacity to affect base target is present, but **the two flag-selected base curves within each operating branch are identical in this donor**. The flags also feed other control paths; the exact electrical accessory assignment is not yet proven.

| ROM table | A28D | Delayed state active | Range at 19 knots (counts / approx RPM) |
|---|---:|---:|---|
| $C1CC | 0 | no | 3200–5376 / 625–1050 |
| $C1F2 | 0 | yes | same as C1CC |
| $C218 | 1 | no | 2816–4224 / 550–825 |
| $C23E | 1 | yes | same as C218 |

The two operating branches are gear/load-dependent, not simply hot versus cold; the test column named `gear` is the **A28D selector**, not a physical gear measurement. The separate cold-air latch sets when ECT < $C265=156 and IAT < $C264, holds while ECT <= $C266=163; it selects $C268 (branch 1) or $C28E (branch 0) for $A2AA. This is a term in the later additive target path, not included in the base curve.

The $A28E startup latch is true for engine age $9A98 <= $C340=800, or for a previous latch with VSS <= $C342=1280 and TPS <= $C344. At age zero, load independent start curves $C2D2 and $C2F8 into $A2CA/$A2CC; initialize deadlines A2FE/A302. Then decrement the respective offset by 26 counts when the age is strictly above C346=320 / C348=1600 and the deadline is due, advancing deadlines by C34A/C34C (320 each). If the hold drops, clear both. These are internal time counts, not independently established milliseconds. $A2CE selects CA for A28D=1 and CC for A28D=0.

$04CF9C first selects A2BE/A2C0 and derives a Q11 ratio in A282: C0 has priority, sets A291, and divides by the selected A2BA/BC; otherwise BE sets A290 and divides by coolant table C3BA/C3E0. Zero divisor yields zero; maximum ratio is 2048. It also filters prior absolute error into A280, or takes the largest enabled floor C326/C324/C322; stopped uses BA1A. C31E and C328 are zero on this donor, so the derived $A2B8 bias remains zero even though the code supports a nonzero calibration.

The final calculation (RAM words unless indicated):

```
target = A2A0 when 9D8A is true
otherwise:
    total = (A2A2 + A2CE + A284 + A28A) modulo 65536
    target = saturate_u16(total +/- 9D8C)   # add if 9D8B nonzero
target = min(target, ROM16[EFA6] if B788.2 else ROM16[C2BA])
A27E = target
A286 = clamp(9A94 - target, -10240, +10240)
```

Normal donor ceiling C2BA is 5376 (~1050 RPM); alternate ceiling EFA6 is 10240 (~2000 RPM). The target has no universal fixed idle speed, and base values are not complete desired RPM. The follow-up [target and transient investigation](idle_transient.md#1-idle-target-elevation-and-its-separate-airflow-compensation) verifies the $A284 speed interpolation and the $A28A additive-demand ramp; the [adaptive contributors](idle_adaptive.md) and [range and scheduler follow-up](idle_state.md) verify additional input producers.

## Idle-air feedback admission and proportional correction

$0482C2 → $02DE72 is the 2-tick idle parent. At $02DEDC, $98EC = TPS code ($9C9C) < BBCC=4, $98EF = VSS ($9A8E) < BBCE=512. Their AND is $98C9. Delayed qualification $98D4 requires $98C9, $98DE and the deadline $995C; whenever that combination is false, reset $995C to now + BBD0=120. Prior nonnegative RPM error sets the $98C6 latch.

At $02E1B2–$02E258, $994A = abs(A286). Inhibit on $98F0 or any of $98C2/$98D6/$98ED/$9CF0/$9CEF. Positive error requires age >= $9FA2 and delayed closed/slow qualification $98D4. Nonpositive error normally requires age >= $9FA4, but if $98C6 and coolant >= ROM byte BD06=41 then the age limit is zero and $98EB records whether age is below $9FA4. Nonpositive error admits either closed/slow or an absolute error > A284 with the donor ROM option 148ED clear. Thus recovery from speed droop can be admitted even before the normal closed-throttle delay.

$02E2B6 calls **$056A04** to compute a signed proportional air term. The magnitude starts at abs(error). For positive error and VSS above BD66 (or BD68 if $98E9 already set), set $98E9 and cap error magnitude at BD6A. The piecewise coordinate below is also used in the increment lookup; the two stages have separate calibration curves.

```
x = min(2560, 4*e       if e <= 256
              else e+768 if e <= 1024
              else e/2+1280)
```

Divisions truncate. Until $98C6 is set, or engine age > $9FA4, the proportional output is zero. Otherwise the lookup is:

| Selector $98CC | Error/state | ROM table |
|---|---|---|
| 0 | positive / nonpositive | $BD82 / $BD6C |
| 1 | positive, admitted | $BDDA |
| 1 | nonpositive, admitted, $98C3 set | $BDF0 |
| 1 | nonpositive, admitted, $98C3 clear | $BDC4 |
| 1 | positive, not admitted | $BDAE |
| 1 | nonpositive, not admitted | $BD98 |

$9936 holds the effective absolute error; $9938 is the unsigned curve result. $994C is negative for overspeed and positive for underspeed (including the zero-error lookup). The actual seven table instructions occur at $056A94 through $056B04; these PCs lie in previously omitted portions of the sparse listing. The verifier executes the original instructions from the exact image.

## Incremental feedback and learning

$02E2BC calls $047392; its normal admitted path selects the unsigned $991C adjustment magnitude. At $0473BE–$047456, zero it for saturation ($992E >= $7FFF and error <= 0), otherwise use overrides BCAA/BCAC when $9A0E is set, or the four separate curves BCF0/BCC4 (positive error, selector 1/0), BCDA/BCAE (nonpositive error, selector 1/0), with the piecewise axis above. Non-admitted parent path clears $991C. This is an incremental move amount rather than a proportional air correction.

The original helper **$045C26** (called at $047456) confirms the signed/incremental distinction. In the tested ordinary non-transient branch ($9922=0, no transient flags, no excess-air multiplier), underspeed first cancels a negative $9952 offset toward zero, then increases learned air $9918; overspeed first cancels a positive offset, then decreases learned air. Limits include $9CED: nonpositive error, warm coolant above C03E, current $9916 above C040 or C042 by load-state selector; and $9CEE: positive error with absolute error > C046 and $98C7 indicating zero demand. Either inhibits further adjustment and sets $98E3. These are explicit anti-windup mechanisms, not a single mathematical PID gain.

The full helper also redistributes increments across $9922, four learned-air state words, and a multiplier path, including saturation and transfer across operating modes. The [adaptive redistribution follow-up](idle_adaptive.md) and [four-mode memory follow-up](idle_memory.md) verify these branches, including the companion selector/memory helper $04EB2C, with isolated worker cases. The current tests do not claim complete learned-air management or physical air calibration.

## Air demand and target position

$02E2C2–$02E31E sums the following eight terms, saturating the result to 0–32767:

```
9926 = clamp(s16(994C) + s16(9952) + 9916 + 991E +
             s16(98C0) + 98DC + 9958 + 9922, 0, 32767)
9928 = min(32767, (98FE * 9926 / 2048) modulo 65536)
9930 = saturate_s16(trunc(s16(9902) * s16(9932) / 2048))
9910 = min(32767, (9900 * 9908 / 2048) modulo 65536)
992E = clamp(9928 + s16(9930) + 9954 + 9910, 0, 32767)
98CA = BE6C if engine stopped and ECT < BA30 else 992E
```

$9F92 admits the later learning path when $98D7 is set and the selected $9912/$9914 and $991C are zero. $98C7 records zero selected demand. A separate calculation stores $9F94 as the nonnegative difference between the position curve at total air and the curve after subtracting $A410 times C170/512 (with bounds). This preserves air-to-position nonlinearity rather than treating a specific air addition as a fixed number of steps.

$02E656–$02E6B2 converts the selected demand via unsigned ROM word curve **$BA46**, index `min(4096, demand/8)`. There are 17 knots:

| Q8 row index | Demand | Base position |
|---:|---:|---:|
| 0 | 0 | 0 |
| 2 | 4096 | 60 |
| 4 | 8192 | 120 |
| 8 | 16384 | 180 |
| 12 | 24576 | 229 |
| 16 | 32768 | 310 |

Full sequence: 0, 31, 60, 90, 120, 142, 156, 168, 180, 194, 206, 217, 229, 242, 258, 279, 310. Fractional interpolation occurs between knots; maximum 32767 calculated air reaches essentially the last knot. An override $98F1 uses $9FA0 directly; alternate $AB12 selects $AB14/8 instead of the normal demand. Otherwise add $98F4 when $98F2 is set, cap at 400; subtract it with floor zero when clear. The resulting word is **$BE78**. The normal curve does not itself reach 400.

The [transient investigation](idle_transient.md) verifies signed $98C0 pre-engage/release accessory compensation, $9952 startup reserve decay, $991E target-related air, $98DC auxiliary request and the separate $9954 throttle follower added after the subtotal gain. No physical flow unit has been assigned to the RAM words.

## Motor command and hardware boundary

Application vector 66 at $056B4E calls $0500F2 at $056B72. The interrupt compares tracked position $BE7A to target $BE78. Each allowed event increments or decrements by **one** and advances or reverses two-bit phase $9CEC. $9CEF inhibits movement (copies tracked position to $9D1A); reset/homing $9CF0 and direct-position correction $9CF2/$9CF4 use separate paths, not the normal replay.

The normal movement sets the opposing direction lock. Before reversing, compare the modulo-65536 timer difference from $81E2 to **0x040D (1037 counts)**, using last-open $9D00/lock $9CFE or last-close $9D02/lock $9CFF. This prevents immediate reversal; no physical time conversion is asserted.

| Software phase | ROM $23BCC byte | FFC002 bits 3:2 |
|---:|---:|---|
| 0 | 0 | 00 |
| 1 | 1 | 01 |
| 2 | 3 | 11 |
| 3 | 2 | 10 |

At $050264 a byte lookup produces this Gray-code pattern, shifts left two, and replaces only bits 2 and 3 of shadow $9D5E. $05027C writes that shadow to **$FFC002**. Other bits remain intact. This is the logical output code, not a direct four-coil winding map. SIM startup $050014/$05001C writes the CS2 configuration from $232C6/$232C8 (CSBAR=$FFC1, CSOR=$7C20); FFC002 is in that external address window rather than CS4 or the SCI/QSPI controller. Board tracing should follow that chip-select and the output latch/driver, not assume a CPU GPIO is connected to the motor.

The interrupt rate scheduler at $02E730–$02E804 independently selects BA24/BA26/BA28/BA2A = 80/256/80/200 depending on state, or zero on inhibit. Limit requested value to 200 above BA2E=10240 RPM counts, disable values below 43, and update only when different from $98CE and deadline $9964 has passed. After a change advance the deadline by BA2C=8. Nonzero rate clears FA24.0, writes FA25 = min(255, (clamp(84992/rate, 8, 2048)+4)/8), and writes FA22=0x0142; disabled writes FA22=0x0042. This is consistent with a periodic interrupt timer, not a TPU coil PWM output. Measured timing and physical output coding are still required before assigning steps/sec or the individual winding polarity.

## Parallel idle spark feedback

$026186–$026206 admits the idle spark term using a separate latch $9A6D with TPS hysteresis (C9F1=4 to enter, C9F0=5 to hold), VSS < C9E8=38400, age >= C9EA=16, ECT strictly between C939=2 and C938=227, and on positive error an additional $98D2 <= C9B6=1638 gate. B786.2 selects an override from B786.1. This gate is different from the air-feedback admission.

$02620E–$026388 clamps signed RPM error to ±1280 (~250 RPM) and interpolates one of three signed word curves:

| Error e (counts) | ROM | Index |
|---|---|---|
| e < −256 | $D8F6 | (e+1280)*128/51 |
| −256 <= e < 256 | $D90C | (e+256)*256/51 |
| e >= 256 | $D922 | (e−256)*128/51 |

The signed curve result is $A1A2. Select MAP gain C8B0 for nonnegative or C8D6 for negative; negative also takes VSS gain C8FC at min(3840, VSS/2), otherwise VSS gain=2048. Multiply and truncate twice in Q11. Add separate signed curve D8D4, indexed by clamp(4*($9A8C−1536),0,4096), with normal angle clamps. The final correction $9A1A is bounded to ±C8AE=192 = ±12 crank degrees at 16 counts/degree (see [spark angle scale](spark_control.md)). Add it to the existing spark sum. Disabled branch zeros A1A2 and 9A1A. It does not explicitly clear the separate historical 9A54 term; the trial initializes that word before each separate invocation.

## Verification and limits

| Snapshot | Retained rows |
|---|---:|
| [Target preparation](idle_base.csv) | 224 |
| [Target aggregation](idle_target.csv) | 768 |
| [Air admission](idle_gate.csv) | 768 |
| [Air sum/position](idle_air.csv) | 1,728 |
| [Spark adjustment](idle_spark.csv) | 1,800 |
| [Stepper interrupt](idle_step.csv) | 1,800 |
| [Spark gate](idle_spark_gate.csv) | 1,152 |
| [Interrupt rate](idle_rate.csv) | 384 |
| [Feedback increment](idle_feedback.csv) | 144 |
| [Proportional air](idle_proportional.csv) | 1,408 |
| [Ordinary incremental air/limits](idle_integral.csv) | 576 |
| **Total** | **10,752** |

[Verifier](idle_control.py) checks independently calculated values against the exact original instructions; [snapshot and replay tests](test_idle_control.py) exercise boundaries including both signs, admission delays, timer wrap, speed thresholds, 0/400 positions and forced/inhibited modes. This is not a full-boot engine dynamics test: synthetic RAM states select workers and branch boundaries, and the stepper fixture only records CPU-side byte writes. The follow-up [parking and learned-air investigation](idle_memory.md) now verifies startup position initialization, key-off homing/parking, four-mode air selection and IAT compensation transfers. The [idle O2 investigation](idle_oxygen.md) verifies the stock calibrated branch. The subsequent [transient worker replay](idle_transient.md) verifies six additional matrices; the [DFCO coordination follow-up](idle_dfco.md) verifies the $9932 five-state signed airflow correction and its contribution after the subtotal gain. The [adaptive idle follow-up](idle_adaptive.md) checks the remaining target contributors and reserve redistribution in original workers. Physical output verification remains open.

```sh
export BLACKBOX_BIN=blackbox/private/BlackBox_512KiB_16263425.bin
python3 -m pip install unicorn==2.1.4
python3 blackbox/idle_control.py "$BLACKBOX_BIN"
python3 -m unittest discover -s blackbox -p test_idle_control.py -v
```

The [range and scheduler follow-up](idle_state.md) now executes a fresh stock scheduler boot with synthetic external input changes, verifies the target/airflow chain and motor state, and respects interrupt disable/re-enable. Actual accessory-load, VSS and bench captures remain open. Correlate the CS2 output sequence with passive scope capture before assigning pins; leave the 7427 and 7060 maps separate.
