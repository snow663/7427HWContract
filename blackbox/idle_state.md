# OS 16263425 · Idle range selection, retained flags and scheduled execution

The exact [512-KiB donor](reference.json), SHA-256 96944509df1f725a2b70af8ab8af9947c7fd7469efe9d9306679ac85ffd129cc, remains read-only. This follows [idle control](idle_control.md), [idle memory](idle_memory.md), [idle transients](idle_transient.md) and [adaptive idle contributors](idle_adaptive.md). It establishes the actual producers of the remaining important idle-controller inhibit flags and the range-dependent airflow transition. Independent arithmetic is compared with original instructions, not a ported replacement.

## 1. Range input and delayed selector

The 2-tick task $04825E reads byte $FF8800 at $048286, shifts right three and masks to three bits. ROM $023B8E maps the eight encoded patterns into $9D64; $9D63 substitutes 3 when that table yields 7.

| Bits 5:3 | $9D64 | $9D63 |
| ---: | ---: | ---: |
| 0 | 7 | 3 |
| 1 | 3 | 3 |
| 2 | 7 | 3 |
| 3 | 2 | 2 |
| 4 | 4 | 4 |
| 5 | 6 | 6 |
| 6 | 0 | 0 |
| 7 | 1 | 1 |

These are decoded electrical input patterns and firmware range codes, not physical PRNDL assignments. The literal SIM setup at $050024/$05002C writes CS3 registers $FA58/$FA5A from $232CA/$232CC (= $FF88/$D820); the input is in that external aperture, not an identified CPU GPIO. Only pattern 5 yields the normal donor $9D63 > 4 condition. A separate ROM option $148ED (zero in this donor) bypasses range interpretation and selects $98CC=1. Do not import 7427 selector codes.

While running, at $02DF54–$02DF6E, $98D0 becomes (range code >4), and D1.B indicates its change. $98D0 is **not** the selected learned-air bank $98CC. $061FEE resets $98CC to 0 and $98D0 to 1 with this calibration when the input power/running conditions trigger the nonrunning reset.

## 2. MAP/RPM delta detection and bank transfer

At $02DF6E–$02DFE6, combined closed/slow qualification $98C9 controls the baselines:

- Qualified: blend prior $9942 toward MAP $9CA0 using Q8 $BC1E=35, and prior $9944 toward actual RPM $9A94 using Q8 $BC20=35. Retain only positive MAP increase $9946 = max(0, MAP - filtered MAP), and RPM drop $9948 = max(0, filtered RPM - actual RPM).
- Not qualified: overwrite filtered words with current MAP/RPM and zero both deltas.

Independently calculate $9FC8 from $9956 using the $BC2A TFT-index curve. It is the maximum buildup of shift-associated air, with 17 knots spanning 2359 to 1311. $05DF50 supplies $9956=16*$9CAB and cold flag $98EE = ($9CAB < $BC98=27). $038EEA–$038F04 obtains $9CAB by adding 54 to the filtered signed TFT $A31A and clipping as a signed word into 0..255. $05DF50 also generates nonlinear ECT index $992A and IAT index $9940=min(3072,IAT*16), plus the $BD28/$BD42 IAT corrections $9FB6/$9FB8.

### Range change to $98D0=1 (selector 0)

At $02DFFC–$02E142, if prior selector was 1, set recent-transition deadline $9FEA = now + $C0A0=56. Clear pending flag $98E6. Using calibrated bounds, bring the selector-0 multiplier and selected learned-air word into a window around their selector-1 counterparts:

- If $9914 > 0, clamp $990C between $990A - Q11($990A*$BBC6=612) and $990A + Q11($990A*$BBC4=614), clipped to 0..32767.
- If loaded, clamp $991A around $98C4; else clamp $BE66 around $BE60. Lower side subtracts $BD20=13107; upper adds $BD22=6554.
- Set shift air $9958 from $BC72, clear $98CC to select bank 0.
- Hold deadline $9FF8 = now + $BC94=192; inhibit deadline $9FFC = hold + $BC96=96. If cold TFT, add $BC9E=224 to hold and another $BCA0=160 to inhibit. Set $98ED as long as the total duration is nonzero.

### Range change to $98D0=0 (pending selector 1)

At $02E144, set $98E6=1, $9FE2=now+$BC26=800; do not immediately change $98CC. At $02E15A check:

1. If $9946 >= $BC22=1229, or $9948 >= $BC24=77, or the passed slow-VSS flag is false, clear pending and call $054800 with fast-transition argument 1.
2. Otherwise if now >= $9FE2 **or** now < the $9FEA recent-transition deadline, clear pending and call it with argument 0.
3. Otherwise wait, retaining the current bank.

$054800 does the opposite clamp. If $9912 is positive, bound $990A using $990C minus Q11($990C*$BBCA=205), and $990C plus Q11($990C*$BBC8=5120); the upper incremental term saturates at 32767 before adding the base and clipping again. Bound $98C4 around $991A, or $BE60 around $BE66, subtracting $BD22 and adding $BD20. With argument 1 load initial $9958 from $BC4C; argument 0 leaves the existing shift air untouched. Set $98CC=1, hold now+$BC6E=144, inhibit until hold+$BC70=120. Cold TFT extends hold by $BC9A=128, inhibit by another $BC9C=40.

The selected bank is copied to $A28D at $02E1A6 before calculating desired RPM at $04CF9C. The bounded replay includes both load states, both temperature cases, prior pending states, the MAP and RPM thresholds, the recent-transition shortcut and timeout. The independent model includes the instructions in $054800, rather than stubbing that call.

## 3. Separate 4-tick ramp and feedback inhibit

The $058ECC 4-tick task calls $038F10 at $058F56. At $0393F0–$03946E after the previously mapped dashpot computation:

- If running and pending ($98E6), increase $9958 by $BC28=164, saturate to 32767, then limit to $9FC8. Set $98ED when the limit is nonzero.
- If running and no longer pending, before $9FF8 set $98ED. At/after $9FF8, clear $9958 only if signed error $A286 >= -$BA18=-384; if further underspeed retain air. Independently clear inhibit at/after $9FFC.
- If stopped, this tail retains the two states; nonrunning idle reset elsewhere clears them.
- $A293 records whether $9958 is nonzero.

Consequently the ramp may remain in the subtotal after feedback has been readmitted. Time windows and RPM guard are separate, not a single delayed enable. $98ED inhibits the incremental idle feedback at $02E21C.

## 4. MAP-transient adaptive-reserve flag

At $02E258 after feedback admission $98D7 is determined, $98E8 tracks the previous admission value.

| Admission transition | Action at $02E258–$02E2B2 |
| --- | --- |
| Not admitted | Clear $98E4 |
| Newly admitted | Initialize $9920=MAP, $9968=now; retain prior $98E4 |
| Continuously admitted | $98E4 = (max(0, MAP-$9920) >= $BD08=717); if now >= $9968 update $9920 and set $9968=now+$BD0A=32 |

The comparison happens **before** updating MAP history on the deadline. $98E4 is a distinct producer of reserve-learning diversion in $045C26, not a duplicate of the startup-feedback flag $98EB. Stock initialization $06684C–$066860 clears both admission history and MAP flag and seeds the two histories.

## 5. Voltage inhibit and timer

The voltage candidate $99C7 feeds two producers of $9CA9 ($04C79E/$04FF46), set if code >171. At $02DE7A–$02DEB8:

- If $9D51 is clear: clear $9CEF and $98E2; retain $98E1.
- Otherwise if code < $BA21=85, set $9CEF and $98E2.
- With code >=85, copy $9CA9 to $9CEF. Code <= $BA22=105 sets $98E2; otherwise clear both $98E1 and $98E2.
- $98E1 is initialized to 1 at $0668AC, then cleared on normal voltage recovery. It is not reasserted by this voltage worker.

$9CEF blocks feedback and inhibits motion in the periodic handler. At the tail of $02DE72 ($02E730–$02E804) select IAC interrupt-rate request from $BA24/$26/$28/$2A, or zero if inhibited. Zero writes $FA22=$2328C=0x0042, disabling the vector-66 interrupt level; nonzero uses $2328E=0x0142. The [existing rate replay](idle_control.md) covers the divider, deadline and limits. This is a timer disable, not just a demand held at zero. The motor phase and actual tracked position remain separate from target.

## 6. Internal position-control decode

At $02DCC2–$02DE34 (inside the 16-tick worker), decode packed $AED4 (mode, sign, magnitude) supplied by $055AFE and neighboring shared-buffer writes. Unlike the separate $AED8 desired RPM command, this selects **position** override and homing.

- $B788.3: force absolute position $A9F8 into $9FA0, set $98F0/$98F1, clear offset $98F4 and set positive sign $98F2.
- Otherwise consume one-shot $B786.3, clear that bit and call $065BFE to reinitialize homing; force position=400, $9CF0=1, clear $98E3, invoke $061A7A defaults. Disable overrides.
- Otherwise $A28F or mode 1 with nonzero sign requests homing once through $9F9F. A retained asserted request avoids repeated reinitialization.
- Mode 1 with zero sign enables absolute position; mode 2 selects magnitude $98F4 and positive sign iff sign is zero; $98F0=$BA1F=1 in this donor, so mode 2 also suppresses incremental feedback. Neither activates repeated homing.
- Other modes: if $B786.0 is set, clear absolute-enable and set feedback inhibit to inverse of $B787.7, retain old direction/magnitude and $9F9F. $B787.7 by itself does not select this branch. Otherwise clear offset, absolute-enable, feedback inhibit and one-shot home flag; set positive sign.
- $9F91 marks mode 1/2 from $AED4 regardless of the earlier forced branch. $9F90 is true only with no absolute override, no additive position offset, no homing and no voltage inhibit; it is consumed at $032DFE. These are internal controls, not verified external diagnostic commands.

The model executes actual nested homing/default initialization calls at $065BFE and verifies their observed homing outputs. The flag table uses original RAM assignments and independent predicted outputs. The purpose of every shared-buffer external source is not assigned.

## 7. Full scheduled chronology

In addition to the isolated workers, the new fixture starts at the reset vector, uses the real application vectors, and follows the stock scheduler with synthetic **external** stimulus values. It does not force engine-running, idle-admission, bank, fuel-authorization or air-command RAM fields. The only modeled inputs are the established QSPI RX response bytes, decoded range electrical input register $FF8800, reference TPU period/count and the advancing synthetic $81E2 timer. The model does not couple commanded airflow to crank acceleration.

The actual 2-, 4- and 16-tick task order is checked on every modeled round (first runs at software counts 2, 4 and 16; round index starts at tick 2). The task order is vector-66 IAC stepper if enabled, then TPU7 scheduler work with the 2-tick task preceding the 4-tick task, preceding the 16-tick task when due. The voltage inhibit is respected — level-zero vector 66 is not injected. The checksum scan in the real later startup period requires a longer instruction budget, not bypassed checks or a synthetic scheduler return.

Independent checks at real instruction boundaries verify range decode, supply/voltage gate, filtered range deltas, RPM target and signed error, feedback admission, subtotal, scaled final airflow, IAC position curve, stepper state/phase and actual $FFC002 shadow publication. The reference fixture also retains its previous normal command-publication and fast MAP/TPS checks. At the end the mapped ROM is checked byte-for-byte unchanged.

The schedule uses artificial steady, range-change, underspeed, throttle-opening, throttle-closure and voltage stimuli. It retains every modeled round. Selected observed round indices (software time is round+1):

| Round | Observation | Target raw | Shift air | Rate |
| ---: | --- | ---: | ---: | ---: |
| 41 | Running, selector 1, inhibit asserted | 3451 | 655 | 200 |
| 97 | Decoded code 6, selector 0 | 3005 | 262 | 200 |
| 161 | Decoded code 4, selector 1 after underspeed/load stimulus | 3451 | 655 | 200 |
| 427 | Shift air and shift inhibit clear | 3072 | 0 | 200 |
| 495 | Low-voltage rate selected | 3072 | 0 | 80 |
| 511 | High-voltage inhibit, timer level zero | 3072 | 0 | 0 |
| 527 | Rate returns and air feedback is admitted | 3072 | 0 | 200 |

Across 564 rounds there are 548 actual vector-66 motor checks, 281 target and final-air checks, and 262 running admission checks. The pending flag exits before the end-of-round sample in these particular range changes, and the MAP reserve flag never asserts in this schedule; their persistent pending and positive MAP-gate branches are verified by isolated original-worker matrices, not by this integration scenario. The stock no-message fuel inhibit is left intact. It is a deterministic software integration test, not truck data, an accurate time-base emulation, or a prediction of physical engine/stepper behavior. Do not confuse the normalized range codes with a confirmed physical gear or the reported raw voltage values with calibrated volts.

## 8. Verification and remaining boundaries

| Evidence | Rows |
| --- | ---: |
| [Range input decode](idle_state_range.csv) | 32 |
| [Supply gate](idle_state_supply.csv) | 44 |
| [Selector transitions and memory bounds](idle_state_selector.csv) | 2880 |
| [Shift airflow and hold deadlines](idle_state_shift_air.csv) | 1536 |
| [MAP reserve gate](idle_state_map_gate.csv) | 144 |
| [Temperature indices](idle_state_temp.csv) | 100 |
| [Position override and homing](idle_state_override.csv) | 2048 |
| [Scheduled execution](idle_state_boot.csv) | 564 |
| **Total** | **7348** |

[Verifier](idle_state.py) and [tests](test_idle_state.py):

```sh
export BLACKBOX_BIN=blackbox/private/BlackBox_512KiB_16263425.bin
python3 blackbox/idle_state.py "$BLACKBOX_BIN"
python3 -m unittest discover -s blackbox -p test_idle_state.py -v
```

Follow-up: [vehicle speed capture and accessory-load request](vehicle_accessory.md) links both input producers to full scheduler scenarios, including anticipatory air and actual output engagement/release. Remaining: characterize real ECU pin-level stimuli, timing and bus output with a bench setup rather than forced internal flags. This is a Black Box donor-specific study. The 7427 and 7060 firmware/definitions are untouched.
