# Speed-dependent TPU output, P0500 detection and cooling-related outputs

GM Black Box OS 16263425, exact 512 KiB donor with the SHA-256 in [reference.json](reference.json). Extends the [vehicle-speed and accessory producer study](vehicle_accessory.md). All execution uses the original image, not patched code or substituted workers. The short peripheral/RAM references below use the existing $FFxxxx hardware model.

## 1. Three-state speed output and TPU publication

The one-tick worker at $040AF6, after capture and diagnostics, determines the hysteretic class $9AAF at $040DA4–$040DE6. Its **output** tail is now independently modeled from $040DA4 through $040E52.

| Newly selected class | Action |
| --- | --- |
| 0 | Clear $9D5E.5 and publish to $FFC002; write zero to $FFFF12 |
| 1 | Call $065610 every iteration; clear bits 31:30 of longword at $FFFE14; recompute $FFFF12 |
| 2, entered from class 0/1 | Call $064FA8 to set bits 31:30 = binary 01; recompute $FFFF12 |
| 2, retained from class 2 | Do **not** call that mode helper or recompute $FFFF12; retain period |

Both TPU-mode helpers save SR, mask interrupts to IPL 7, read/modify/write the full $FE14 longword, and restore SR. Other bits are preserved. The period worker $062B0E computes:
 
```
period = 0                         if speed is zero or class 0
period = min(32767, 0x4AB333 // speed) otherwise, when called
```

The integer division applies to the raw filtered speed $9A8E, not the diagnostic km/h byte. Division overflow and the $7FFF ceiling select the same saturated result. With nonzero period and $FFFE21.1 (pending), the worker waits for $FFFE18 to become zero, writes ROM[$238E6] = $00000004 into the host-request longword, then clears $FFFE21.1. Zero period never acknowledges that status bit here. Retained class 2 skips the entire helper, including pending acknowledgement.

The common tail always writes the pair `period, 2*period` to $FFFF04/$FFFF06, using $FFFF12 as the source. On **entry** from class 0 to either nonzero class it issues ROM[$238E2] = $0000000C as a second distinct host request and sets $9D5E.5, publishing it to $FFC002. Class 1/2 transitions while already enabled do not reissue that startup request. The final store writes the new class to $9AAF. The pair, request word(s), status clear, latch stores and retained-mode differences are checked in exact write order.

There are separate TPU parameter slots at $FFFF00 and $FFFF10, initialized at $04E6E4–$04E710. The output here is consistent with a speed-related pulse-output path, but the physical pin, output waveform and role of the two TPU channels/sequence bits are unconfirmed. In particular it is incorrect to model the high-speed class as continuously updating the CPU's inverse-speed period on every sample. Other TPU behavior may generate the waveform in that state; no TPU microcode or bench waveform has been established.

**Correction to prior report:** ROM[$238EA] (the capture request at $040B04) is $00010000, not $00000004; the latter belongs to $238E6. The existing capture arithmetic replay was unaffected because host request completion was modeled generically. The output-tail matrix now verifies the two output-specific request values and order.

## 2. Actual DTC P0500, not just a generic timeout

Item $45 is the word $0500 at ROM[$21FCE + 4*$45] = $220E2; the record contains `05 00 1F 01`. Group index is $1F (31). The ROM classification byte at $A5D4+$45=$A619 is 0. The monitor begins at $040CD4. It does not directly test $9AAE, and is **separate from** the fast no-edge capture invalidation. Its two counters are $9AA4 (fault qualification) and $9AA6 (pass/neutralization qualification).

| Operand | Stock limit | Exact test |
| --- | ---: | --- |
| $9A8E filtered speed | $F0EE = 256 | speed > 256 increments pass counter |
| $BB2F.1 | group bit 17 | group set also increments pass counter, irrespective of speed |
| $9CA0 MAP raw | $F0F0 = 4096 | less than |
| $BE84 ECT raw | $F0F2 = 134 | >= |
| $9A94 RPM raw | $F0F4 = 7168, $F0F6 = 22528 | strictly between |
| $9C9C TPS raw | $F0F8 = 8 | less than |
| Both counters | $F0EC * 16 = 800 | threshold |

The ROM DTC group 17 contains entries $04/$05/$06, P0106/P0107/P0108; these are the MAP-range/low/high diagnostic family. A pass-count increment with that group active is therefore a monitor-neutralization route, not evidence that the VSS is healthy.

At each one-tick call:

1. If group 17 is active or filtered speed >256, increment $9AA6 with saturation. Do not clear $9AA4 in this branch.
2. Otherwise, if all MAP, ECT, RPM and TPS comparisons above qualify and $9AA4 is less than 800, increment $9AA4 with saturation without clearing $9AA6.
3. Otherwise clear both counts.
4. At $040D60 if fault count >=800 and $BA8A.6 is clear, call $053B4C with D0=$45 and clear both counts. If that path is not taken and pass count >=800, call $060DA8 with D0=$45 and clear both counts.
5. A diagnostic-manager inhibit does not prevent those counter resets.

This is a time-qualified **zero/very-low vehicle speed under a selected operating condition** test, not a declaration that the vehicle is actually moving when no edges exist. The RPM boundaries correspond approximately to 1400/4400 RPM on the previously mapped scale; the speed limit corresponds to about 1.61 km/h. Other values are left raw.

The original diagnostic helpers run in the bounded replay. The set helper requires $BC16, no $A789 inhibit, and either normal mode or admitted optional external mode ($A9E8/$A9F3). Its ROM classification check is retained; it is not a RAM field. The clear helper independently requires no $A789 inhibit. In a clean fault sequence the actual status $BA8A goes from $00 to $64 after 800 qualifying monitor calls; the real helper also sets the aggregate active count, group-31 count and bit 31 of $BB2E longword. After another 800 calls with speed >256, status becomes $25 (active bit cleared, other history bits retained), with the associated counts and group bit cleared. No DTC code string is inserted by the replay; the ROM table entry is the mapping source.

The matrix verifies exact boundary comparisons, saturation, counters retaining across opposing branches, prior active state and the manager's admission behavior. The 1,602-call sequence exercises set and clear without resetting the fixture between calls. This test does not claim persistent nonvolatile fault storage, MIL policy or an external diagnostic readout transaction.

## 3. Primary cooling-related input and output

The **sixteen-tick task** $037800 invokes $03E71A at $037878; the subsequent $02D4D6 consumes secondary-load flags. $05870C increments the shared deadline clock $9BD0 on every **two-tick** invocation, and clears each slot on exact equality. The primary path uses an active-low external sample from $FF8800.1 ($03E722), a separate lane from the range decode in bits 5:3.

| RAM/config | Function |
| --- | --- |
| $ACA2 | Last normalized active-low input |
| $9BF9 / $9BE4 | Debounce pending / deadline, ROM[$F0AC]=1 |
| $AC9A | Debounced external request |
| $F0A7 = 1 | Primary output branch enabled |
| $ACB1 | Retained start qualification |
| $9BFD / $9BEC | Start delay / deadline, ROM[$B9FA]=16 clocks |
| $9BCC | Primary output active |
| $9BFE / $9BEE | Minimum-on hold / deadline, ROM[$B9FC]=2400 clocks |
| $9D5E.0 | Output-shadow bit; published to $FFC002 at $065916 |

With engine running and the normal module-absent path selected:

- When off, request must be high and filtered speed strictly less than ROM[$BA00]=11520 (about 72.45 km/h). Set start qualification and delay on first eligible call.
- On later eligible invocation after the timer is clear, set $9BCC and $9D5E.0, and begin the minimum-on hold.
- If request disappears or speed reaches the start limit before turn-on, clear start qualification; the timer flag/deadline remain separate retained state.
- When on, retain output while minimum-on hold is active. After expiration, turn off if request is absent **or** speed is greater than ROM[$B9FE]=12800 (about 80.50 km/h). Equality retains output when request remains asserted. Thus the start and stop speeds are different.
- Engine not running clears output and its shadow regardless of hold. It does not clear every timer latch on that path.

The ordinary enabled branch does not compare ECT directly. This is consistent with a separate cooling or A/C-pressure request input and a road-speed-inhibited fan output, rather than an always-enabled internal ECT thermostat. The physical primary relay, polarity outside the aperture, request switch source and connector pins remain unverified. Optional diagnostic override entry at $03E76C remains static evidence only.

The independent reference checks 5,120 combinations of normalized input, prior debounce, running, prior output, delay/hold, speed thresholds and clock wrap. A timed sequence begins with clock $FFF0, crosses wrap during the start delay, turns on at clock 9, then maintains output for all 2400 clocks after start even when the request is removed and speed is above the stop limit. The test clock is the original firmware's clock, not wall time.

## 4. Secondary ECT-driven branch is disabled in this donor

ROM[$F0A8]=0. The executed branch at $03EACC clears $9BCD and $9BCE and **sets** $9D5F.5 (published to $FFC004 at $06591C). This proves the stock inactive shadow convention; it would be wrong to assume every relay-control bit is active-high. The branch does not clear $9BCF on that disabled route, as confirmed with a seeded prior value. The scheduled boot leaves $9BCF clear on its normal startup state.

For a different calibration with that branch enabled, the static disassembly at $03E910–$03EACA describes:

- Independent ECT and speed comparisons (ECT on $BA03=254, off $BA02=253, and speed limits $BA0C=10240 / $BA08=12800).
- Alternate external-request enable below $BA12=8960, release limit $BA10=12800.
- Preparation $9BCE precedes $9BCD through 16-clock $BA04 delay; minimum-on $BA06=2400 clocks.
- Key-off after-run path with ECT on $BA0E=215, off $BA0A=197, hold $BA14=24000 clocks and power-retention item $9BCF. The stock disabled branch never reaches these tests.
- The existing [idle auxiliary-load replay](idle_transient.md) already traced $9BCE to $98DC and $98D6. In the stock calibration $BCA2/$BCA4/$BCA8=0; the programmed auxiliary air and lock durations are zero. No secondary fan is forced on to manufacture coverage.

Those enabled-branch descriptions are static, not claims that this PCM supports or physically drives a second fan. The exact code also gates after-run startup on shutdown state $9F93=6; $9BCF is consumed at $0588EC in the power retention worker. The hardware path and optional override still need evidence.

## 5. Original reset/scheduler scenario

The new fixture extends the existing TPU/idle read-boundary model with an external $8800.1 sample. It supplies raw captured pulse counts/timestamps, not forced filtered speed or fan state; the prior reference IRQ and QSPI stimulus and independent motor/idle checks remain. The real firmware's one-, two-, eight- and sixteen-tick tasks advance normally.

| Round | Observed state | Speed raw | Output/pair |
| ---: | --- | ---: | --- |
| 74 | Speed class 2 entered | 8549 | Period 572, enable 1 |
| 159 | External request debounced while moving fast; fan remains off | 21884 | Retained period 572 |
| 207 | Speed drops; fan start pending | 976 | Fan off |
| 210 | Speed class 1 recomputes inverse period | 342 | Period 14314 |
| 215 | Speed class 0 clears enable and period | 126 | Period 0 |
| 239 | Primary output and actual modeled latch turn on | 0 | Fan on, hold set |
| 383 | Request absent at high speed, minimum-on hold retains output | 21884 | Fan on |
| 463 | No reference events, engine run latch clears | 0 | Fan off despite hold |

The 600-round run checks 601 speed-output tails, 601 P0500 counter updates, 37 full fan workers, and 601 publications each of the primary and secondary latch bytes. The stock disabled secondary branch remains inactive. Real speed class and request inhibition, actual output latch publication and engine-stop cleanup are demonstrated; P0500 set/clear and full 2400-clock minimum-on expiry are exercised in the separate bounded original-worker sequences, not by artificially advancing time in this scheduled run. The ROM is compared byte-for-byte at the end. These are simulation results, not a physical sensor, fan or vehicle plant.

## 6. Reproducibility

| Evidence | Rows |
| --- | ---: |
| [TPU output and ordered writes](speed_fan_output.csv) | 624 |
| [P0500 threshold matrix](speed_fan_diagnostic.csv) | 1920 |
| [P0500 real helper sequence](speed_fan_diagnostic_sequence.csv) | 1602 |
| [Diagnostic-manager gates](speed_fan_diagnostic_gates.csv) | 32 |
| [Primary/disabled-secondary control matrix](speed_fan_fan.csv) | 5120 |
| [Shared timer and minimum-on chronology](speed_fan_fan_sequence.csv) | 332 |
| [Full scheduler integration](speed_fan_scheduled.csv) | 600 |
| **Total** | **10230** |

[Verifier](speed_fan.py), [tests](test_speed_fan.py).

```sh
export BLACKBOX_BIN=blackbox/private/BlackBox_512KiB_16263425.bin
python3 blackbox/speed_fan.py "$BLACKBOX_BIN"
python3 -m unittest discover -s blackbox -p test_speed_fan.py -v
```

Follow-up: [accessory feedback and reengagement](accessory_feedback.md) verifies the disabled ROM items $82/$83 (P1543/P1544), the operational release/reengagement clocks, startup one-shot and post-output hold admission. The [shared diagnostic manager study](diagnostic_manager.md) now verifies all items, maturation, reporting and readiness. Next: remaining auxiliary-output producers. Physical fan and speed-output identities are still conditional pending continuity/oscilloscope work. The donor and native 7427/7060 firmware are untouched.
