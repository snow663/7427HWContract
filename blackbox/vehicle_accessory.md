# Vehicle speed capture and accessory load request

Exact donor: GM OS 16263425, 512 KiB, SHA-256 as in [reference.json](reference.json). This follow-up traces the producers of the speed and accessory states previously consumed by the [idle controller](idle_state.md), [accessory airflow](idle_transient.md) and [deceleration logic](idle_dfco.md). Addresses are ROM PCs or short RAM/peripheral addresses as indicated; a short hardware address is sign-extended and physically mapped in the $FFxxxx aperture.

## 1. Capture hardware and schedule

The **one-tick task** at $0539FA calls $040AF6 at $053A16. The latter waits for the TPU host-request longword $FFFE18 to clear, writes the ROM longword at $238EA (= $00010000), waits again, then reads:
 
| CPU access | Role established by downstream use |
| --- | --- |
| $040B12: $FFFF80 word | Current 16-bit elapsed-time clock |
| $040B1A: $FFFF60 longword | Bytes +1 and +2..3 supply the 8-bit captured edge counter and 16-bit captured timestamp |
| $9AAC / $9AAA | Previous edge count / previous capture timestamp |
| $9AA8 | Retained elapsed capture interval |
| $9AAD / $9AAE | First capture seen / valid period history |

This is a TPU-side capture, not QSPI RX or UART. Parameter RAM at $FFFF60 belongs to the channel-6 slot, $FFFF80 to channel 8. Initialization at $04E66A and $04E68E writes their initial words; the firmware consumes parameter values rather than sampling a vehicle connector voltage directly. This does **not** yet identify a package pin, external input conditioner, TPU microcode or capture clock frequency.

At $040B2E–$040B88:

- Compute the low-byte difference between new and previous edge counts, allowing modulo-256 rollover. A nonzero difference gives a new interval (timestamp minus prior timestamp modulo 65536). First capture sets $9AAD; a second capture sets $9AAE.
- With no new edge, compute clock minus prior timestamp modulo 65536. Keep the maximum of the retained interval and that age. The estimate can decline continuously even without another edge.
- With no edge and age >= $FBD9 = 64473, clear both seen and valid. A capture interval of zero independently prevents dividing by zero. If the counter advances by an exact multiple of 256 between reads the byte delta is zero; the ROM does not recover that ambiguity here.
- Always update the previous timestamp and edge count.

## 2. Raw speed, filtering, confirmation through PID $0D

After the validity test, let n be the nonzero edge-count difference or 1 for a no-edge estimate; t is the retained elapsed word. For the stock calibration:

| RAM | Calculation (integer arithmetic) |
| --- | --- |
| $9A92 | Saturate $9F5C2*n/t to 65535; values below $133 (307) become zero |
| $9A90 | Separate ratio-scaled estimate; optionally multiply the pre-threshold result by 68/25, saturate, then apply the same 307 minimum |
| $9AA2 | First saturate ($1200000*n)/[$F0DE=22884] to 65535. Multiply by $14C0=5312, divide by 5, divide by t, saturate. Values below 64 become zero; cap at $9600=38400 |
| $9A8E | Unsigned table interpolation between previous $9A8E and new $9AA2, using $F0EA/2=100 as the fractional index on a 256 scale. Results <=64 become zero |

Invalid capture history or zero t produces zero unfiltered estimates, but the final filtered word can decay through several calls. The reference preserves rounding, integer truncation, divide saturation and exact comparison directions. For $9A90 the donor's ordinary selector is $A35C.4; there are also configured sources $AE95.7 or $AE94.6 via $BB1E and $148F7. The matrix exercises the ordinary selector only.

The original Mode 01 PID $0D case at $030FB6 (key index 12 in the $21676 table, dispatched via $0634C4) returns a byte equal to **min(255, floor($9A8E / 159))**. Its standard diagnostic units are km/h; thus the filtered internal speed scale is confirmed in software, not merely a naming guess. The separate freeze-frame builder at $0535C0 uses the same division. A raw 2187 gives 13 km/h, and the calibrated unfiltered ceiling 38400 gives 241 km/h. No physical VSS pulses-per-mile or connector pin are implied by this conversion.

### Three-state speed hysteresis at $040DA4

| Previous $9AAF | Next 0 | Next 1 | Next 2 |
| --- | --- | --- | --- |
| 0 | speed < 141 | 141..384 | >384 |
| 1 | speed <=128 | 129..384 | >384 |
| 2 | speed <=128 | 129..383 | >=384 |

Class 0 clears $9D5E.5 and writes $C002; classes 1/2 select separate helpers at $065610/$064FA8 and may reconfigure a TPU request, $FF04, and the same output bit at $040E4C. This is another distinction between speed measurement and hardware-side speed-dependent output. The arithmetic and class transitions are verified here; the [speed-output follow-up](speed_fan.md) now verifies the actual TPU writes, both diagnostic counters, and the ROM item $45 mapping to P0500. Physical output purpose remains unverified.

## 3. Accessory request, feedback, and clock

The **eight-tick task** at $05E470 calls $0371F4 at $05E494, immediately followed by the airflow worker $046BE2 at $05E49A. The **two-tick task** at $04825E calls $05870C at $0482CE, after its idle worker. $05870C increments the 16-bit clock $9BD0 by one and scans 15 word deadlines starting $9BD2. It clears the corresponding byte in $9BF0..$9BFE on **exact equality** to the new clock, including wrap.

| Sample | Edge detection | Delay / published state |
| --- | --- | --- |
| CPU input $FFC004.0, $0371FC | $ACA0 tracks last raw sample | $B9E0=16 clocks, deadline $9BE0, pending $9BF7, published request $AC9D |
| CPU input $FFC004.7, $03723E | $ACA1 tracks last raw sample | $F0AC=1 clock, deadline $9BE2, pending $9BF8, published feedback $9BC9 |

A raw transition sets the deadline and pending byte; only a subsequent unchanged sample with the pending byte clear publishes the request or feedback. If the input changes again before expiry the deadline restarts. Seeing a published high request sets $ACA3. The feedback branch also timestamps an asserted feedback while output is on and schedules another delay on release; those diagnostic branches are not claimed exhaustively verified. $C004 also has a write shadow $9D5F ($06591C), so CPU reads and writes to the shared aperture are not interchangeable when constructing a hardware model.

## 4. Output interlocks and advance notice to idle control

The ordinary engagement branch at $0376FC–$0377BE requires the debounced high request, startup run-age $9A98 strictly greater than twice the $B9E2 curve at ECT index min($B00, ECT*64/5), ECT <= $B9BD=216, RPM <= $F0AA=25600 raw, and no high-voltage flag $9CA9, feedback $9BC9, reenable timer $9BF6 or additional diagnostic/hold interlocks. The threshold at ECT raw 169 in the integrated scenario is 480 age units. These are internal firmware codes, not degrees Celsius or RPM unless separately scaled.

When permitted:

1. $03779A sets $9BCA (prepare), clears $9BCB (release), installs deadline $9BD2 with $B9BA=24 clocks and pending $9BF0.
2. The next task immediately sees prepare at $046BE2 and preemptively selects load state $98C3 and positive $98C0 airflow before physical output.
3. $037784 sets $9BC8 (output active) and $9D5C.3 when $9BF0 clears. $065910 publishes $9D5C to $FF8802.
4. On release request or another ordinary disqualifier, $0376D0 clears prepare, asserts $9BCB and starts $B9B8=28 clocks on $9BD4/$9BF1. The airflow worker detects output-plus-release and removes learned-load selection, with a negative feed-forward term where calibrated.
5. $037692 clears output and $9D5C.3 once $9BF1 clears, and starts a separate RPM-dependent reengagement deadline using $B9CE. $9BCB may remain set after output has turned off; it is not the inverse of output.

High voltage has a further immediate-clear route at $0587F8. The initial startup-only path at $05874E–$0587B8 can assert output independently of the ordinary request when its separate conditions hold. This explains a brief startup assertion seen in synthetic boots. The output is consistent with compressor clutch control, but physical relay/connector mapping remains open. The bounded engagement trials use the actual timer/control/airflow routines; they initialize normal running conditions and isolate age equality, ECT, RPM and voltage thresholds. They do not test every DTC override, feedback diagnostic or restart-lock branch.

## 5. Scheduled evidence

A fresh boot from the real reset vector progresses through the prior idle/reference fixture. At the hardware boundary it now supplies synthetic TPU edge count / timestamp / clock and bits 0 and 7 of the shared input aperture when read. No software request, output, idle-load, speed, RPM, or fuel-authority flag is forced. The inherited sensor/interrupt/command checks remain active. The first 600 scheduler rounds allow the stock startup age to exceed its threshold; next 100 assert the accessory request at rest; next 100 introduce motion; next 100 drop the request while moving; last 120 stop providing edges.

| Round | Observation | Filtered speed raw | Accessory air raw |
| ---: | --- | ---: | ---: |
| 639 | Request debounced; prepare and load set, output still off | 0 | +517 |
| 687 | Actual output asserted (48 scheduler rounds after prepare) | 0 | +517 |
| 702 | Second captured edge; valid speed and state 2 | 855 | +517 |
| 800 | Stable speed, engine running, output remains on | 2187 | +121 |
| 839 | Release asserted while output still on; preemptive unloading | 2187 | -119 |
| 895 | Output switches off (56 rounds after release) | 2187 | -119 |
| 914 | No-edge estimate crosses class-0 threshold | 125 | -119 |
| 1008 | Capture history and filtered speed both clear | 0 | -119 |

The moving target increases from 3020/3046 at rest to 3321 raw, while air and idle admission change under the existing original consumers. The no-message fuel inhibit remains intact: this scenario does not demonstrate normal fueled driving or prove a physical compressor or wheel-speed input. The model does not include plant dynamics; time is simulated in firmware rounds, not bench-measured seconds. The reported air term after release is signed, and remains negative through the end of this scenario; this is observed retained state, not proof of a physical airflow response.

## 6. Verification

| Snapshot | Rows |
| --- | ---: |
| [Capture arithmetic](vehicle_accessory_capture.csv) | 2880 |
| [Speed classes](vehicle_accessory_state.csv) | 33 |
| [Actual PID $0D formatter](vehicle_accessory_pid.csv) | 771 |
| [Request debounce](vehicle_accessory_debounce.csv) | 64 |
| [Feedback debounce](vehicle_accessory_feedback.csv) | 32 |
| [Deadline scan](vehicle_accessory_deadline.csv) | 18 |
| [Engagement and air worker sequence](vehicle_accessory_engagement.csv) | 245 |
| [Real reset/scheduler scenario](vehicle_accessory_boot.csv) | 1020 |
| **Total** | **5063** |

[Verifier](vehicle_accessory.py), [tests](test_vehicle_accessory.py). Every retained isolated case compares an independent reference with execution of the donor code. The scheduled checks verify input capture, speed classes, debounce, shadow publication, and inherited idle/controller checks (1021 VSS calculations, 1021 speed classes, 127 request checks, 1021 latch publications); the output and load chronology is checked against calibrated delays. ROM mapping is read-only and the scheduled image is explicitly compared to the input bytes.

```sh
export BLACKBOX_BIN=blackbox/private/BlackBox_512KiB_16263425.bin
python3 blackbox/vehicle_accessory.py "$BLACKBOX_BIN"
python3 -m unittest discover -s blackbox -p test_vehicle_accessory.py -v
```

Follow-up: [speed output, P0500 and cooling control](speed_fan.md) verifies the TPU output helpers, item $45, and primary/secondary cooling-output path. The [accessory feedback and reengagement study](accessory_feedback.md) verifies the disabled P1543/P1544 monitors, feedback release, RPM cooldown, startup pulse and automatic reengagement. Physical bench continuity and clock-frequency evidence remain open. No changes to the 7427 or 7060.
