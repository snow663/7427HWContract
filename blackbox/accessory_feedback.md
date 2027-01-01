# Accessory feedback, timed release and automatic reengagement

GM Black Box OS 16263425, exact donor specified in [reference.json](reference.json). This extends the [speed and accessory-load investigation](vehicle_accessory.md) and the [P0500 / cooling-output study](speed_fan.md). Short RAM and peripheral addresses denote the existing $FFxxxx model. All timings are raw firmware clocks or scheduler rounds; bench clock frequency has not been measured. "Accessory" denotes the logical output rather than a confirmed connector or relay identity.

## 1. Feedback input remains active even with its DTCs disabled

At $03723E–$0372D4, the worker samples $FFC004.7. $ACA1 stores the last raw sample; a change starts a one-clock ($F0AC) debounce on $9BF8/$9BE2. While pending, the previously published $9BC9 is retained. After the debounce, the stable sample is published.

On the first published high sample with the output $9BC8 active:

- Set $ACA8 (feedback seen); clear $ACA9 (processed).
- Store $ACAC = ($9BD0 − $ACAE) modulo 65536. $ACAE is the recorded engagement clock. $ACAC is initialized to $FFFF at $066304.

When feedback subsequently falls and $ACA8 was set, clear $ACA8 and load the separate lockout $9BF4/$9BDA with a duration of min(65535, $ACAA × word[$B9C8]). The donor coefficient is 240 clocks per count. An 8-bit count can produce at most 61,200 clocks in this calibration; zero produces no pending timer. This is separate from the ordinary RPM-dependent cooldown. Positive counts in the isolated matrix were intentionally seeded, not observed in the stock running scenario.

## 2. Diagnostic reporting versus operational control

| Item | ROM DTC metadata | Class | Calibration byte |
| --- | --- | --- | --- |
| $82, P1543 | $0221D6: 15 43 0F 02 | $A656=3 | $F0B2=0 |
| $83, P1544 | $0221DA: 15 44 0F 02 | $A657=3 | $F0B3=0 |

At $0372D4, $F0A6=1 selects the normal module-absent branch (D1=1). The check at $0372E6 skips the monitor body ($0372EA–$037454) because the monitor calibration bytes are zero. Neither failure nor recovery helper is called from that body in the stock configuration. The direct failure manager $053B4C independently rejects the class-3 items even when the other tested admission states vary. A seeded status byte is retained, not cleared by this skipped monitor.

The optional body nevertheless reveals its intended internal structure:

- Qualifying first-seen/unprocessed feedback with $ACAC at or below 120 clocks contributes to $ACAB. Each tenth qualifying short response contributes to $ACAA; the count threshold is five for item $82.
- An option with $F0B2=3 can clear the output and update the cycle counter $BEA8; the $F0B3 option uses a threshold of three and item $83.
- The stopped-cycle good counter $BEA9 has threshold 40, with a separate $0605C2 call using item 2.

These are static observations of bypassed branches, not claims of stock fault activation or tested off-calibration behavior. No calibration byte or instruction was patched to force execution. P1543/P1544 are manufacturer-specific; their numeric identifiers and internal behavior do not by themselves establish the physical signal or factory service-manual description.

## 3. Ordinary release and reengagement

The stock $037454–$0377F8 control tail continues after the monitor skip. Its two distinct timing mechanisms are important:

| Function | RAM | Donor limit or delay |
| --- | --- | --- |
| Overspeed recognition | $ACA6, $9BF2/$9BD6 | RPM raw >= 30720 ($F0AE), 32 accessory clocks ($F0B0) |
| Release in progress | $AC9E, $9BCB, $9BF1/$9BD4 | 28 clocks ($B9B8) |
| Ordinary reenable cooldown | $9BF6/$9BDE | $B9CE curve, 400–640 clocks |
| Feedback-derived lock | $9BF4/$9BDA | 240 × count, independent |
| Prepare/engage | $9BCA, $9BF0/$9BD2 | 24 clocks ($B9BA) |
| WOT state | $AC9B, $AC9F, $9BF5/$9BDC | 1600 clocks ($F0BA) on entry |

RPM raw 30720 corresponds to approximately 6000 RPM using the previously established 5.12 raw counts/RPM. A short overspeed excursion clears the overspeed latch without cancelling the timer; a new excursion starts a fresh timer. A sustained excursion starts release once the timer is no longer pending. Request loss, debounced feedback, ECT raw >= 220 ($B9BC), the high-voltage state or WOT can also start ordinary release.

Once $AC9E is set, returning below the initial trigger does not undo the pending release. At expiry the output and shadow bit clear, and **RPM at that instant** selects the cooldown. Index = min($0700, RPM raw >> 4) into $B9CE, with eight points 400, 400, 400, 400, 512, 640, 640, 640. At lower test RPMs the delay is 400; at the overspeed threshold it is 640.

The ordinary reengagement branch requires request high, feedback low, no cooldown/feedback lock, no WOT, no post-output hold, no high voltage, ECT raw <= 216 and RPM raw <= 25600 (approximately 5000 RPM). Run age must be strictly greater than twice the $B9E2 ECT-indexed table, although the separate age-seen latch $ACA7 uses >=. Only then can the 24-clock preparation begin.

The WOT entrance additionally needs speed raw >= $FF00 (65280, $F0B4), TPS raw >= 248 and neither $BB2E.4 nor .5 set. Exit TPS is <= 218. With $F0B8=1 it is the WOT latch, not timer expiry, that prevents engagement. The established filter caps speed at 38400, so this stock WOT threshold is outside the normal filtered range; the boundary test seeds the raw input rather than claiming this occurs in a vehicle.

The $B441.2 test/inhibit path clears output and shadow immediately while retaining other state. Lack of power, or no running qualification with the starter state asserted, clears output, prepare and release. The two-tick worker also has an independent immediate high-voltage shutdown; its behavior must not be collapsed into the ordinary 28-clock release.

### Verified timer sequences (actual timer worker, bounded synthetic fixture)

| Scenario | Release starts | Output off | Prepare again | Output on |
| --- | ---: | ---: | ---: | ---: |
| Overspeed for 24 clocks | — | — | — | stays on |
| RPM drops at clock 44 | 32 | 60 | 460 | 484 |
| RPM drops at clock 80 | 32 | 60 | 700 | 724 |

Steps are relative to the initial overspeed; the internal clock begins at 65521 and wraps. These tests use $05870C and $0371F4 in their periodic relationship. They include unaltered ROM arithmetic and demonstrate both the irrevocable release and the RPM-dependent cooldown selection.

## 4. Additional post-output diagnostic hold

At $037454, donor byte $95B0=1 enables this distinct condition:

- Output active: clear $A54F.3, set $A54F.4 and zero word $A54A.
- Output inactive, prior active marker .4 set, $A54E.6 admitted and count $A54A < word[$95B2]=4000: assert .3 and saturating-add the current task interval to $A54A.
- Otherwise clear both .3 and .4. The .3 bit prohibits ordinary engagement.

The producer of admission $A54E.6 is the bounded tail $042F0C–$042FBA, inside $042E8E, called at $037C90 when $AC14=0 and $AC2D is nonzero. It uses a separate duration accumulator $A55A:

1. RPM raw >= 4608 ($95DA) clears admission and saturating-adds the current task interval to $A55A.
2. RPM below that threshold with speed raw <= 256 ($95D0) causes the low-speed evaluation. If $A55A >= 5120 ($95D8), admission is set only when min(65535, $9A98 / 160 integer quotient) >= 360 ($95C6), otherwise cleared. Below the duration threshold, prior admission is retained. $A55A is cleared in either low-speed case.
3. Independent blocking states clear admission and the accumulator: $A5B0 nonzero, $AC67 neither 0 nor 5, $A4F7 not 7, $AB12 or $A9C0 nonzero, $A55E >= 6 or $A54F.6 set.

The admission tail is independently tested; the upstream readiness-state meaning and complete diagnostic task are still to be resolved.

## 5. Startup pulse, independent of ordinary request

The two-tick worker at $05870C increments $9BD0 and clears pending timers on exact deadline equality. It also owns the startup one-shot, using $AC9C and $ACA5. With no active startup or previously consumed one-shot, high-voltage and starter flags clear, ECT code < 134, IAT code > 45, voltage code > 75 and raw feedback clear, it sets both flags plus output/shadow. The donor has $B9C0=0, so no startup timer is pending.

The active pulse terminates on the next ordinary timer evaluation when no timer is pending, or when hardware word $80BE >= 12, RPM raw >= 1792, or raw feedback is high. A starter state clears an active startup pulse or bypasses new initiation. High voltage clears output immediately but can retain startup-state bits. The one-shot is outside the normal request and preparation path; its physical purpose is not inferred from the pulse alone.

## 6. Original reset/scheduler scenario

At the modeled hardware boundary the input $FFC004.0 remains asserted after round 600 throughout the feedback excursion and recovery. Bits 0/7 are supplied as raw input conditions. The inherited REF, TPU and QSPI fixture remains active; no internal request, diagnostic state, load, RPM, or output latch is forced. The previously observed no-message fuel inhibit remains.

| Scheduler round | Clock | State | Air addition (raw) |
| ---: | ---: | --- | ---: |
| 3 | 2 | Startup one-shot on, no request | 0 |
| 5 | 3 | Startup one-shot off | 0 |
| 639 | 320 | Ordinary prepare | +517 |
| 687 | 344 | Output and hardware latch on | +517 |
| 711 | 356 | Debounced feedback high, release begins, request remains high | −119 |
| 767 | 384 | Output and latch off, 400-clock cooldown starts | −119 |
| 791 | 396 | Feedback clear, separate count-derived lock remains clear | −119 |
| 1567 | 784 | Cooldown clears, reprepare | +517 |
| 1615 | 808 | Output and latch reengage | +517 |
| 1830 | 915 | Engaged, addition decayed | 0 |

The first feedback sample after engagement captured 12 accessory clocks. The load flag falls at the release preparation, before the output turns off. The 28-clock release, 400-clock cooldown and 24-clock preparation correspond to 56, 800 and 48 scheduler rounds respectively in this fixture. Neither DTC activated. All 228 feedback and 228 ordinary-control worker comparisons matched their independent references; the original output shadow and hardware-latch checks also ran. The image was explicitly compared to its input bytes at completion.

## 7. Reproduce

| Evidence | Rows |
| --- | ---: |
| [Feedback timestamp and lock](accessory_feedback_feedback.csv) | 512 |
| [Disabled monitor entrance](accessory_feedback_diagnostic.csv) | 1152 |
| [Direct class-3 manager gate](accessory_feedback_manager.csv) | 96 |
| [Ordinary control and hold](accessory_feedback_control.csv) | 429 |
| [Startup one-shot](accessory_feedback_startup.csv) | 288 |
| [Hold-admission producer](accessory_feedback_hold_admission.csv) | 864 |
| [Overspeed timer sequences](accessory_feedback_rpm_sequences.csv) | 585 |
| [Full reset/scheduler integration](accessory_feedback_scheduled.csv) | 1830 |
| **Total** | **5756** |

[Verifier](accessory_feedback.py), [tests](test_accessory_feedback.py).

```sh
export BLACKBOX_BIN=blackbox/private/BlackBox_512KiB_16263425.bin
python3 blackbox/accessory_feedback.py "$BLACKBOX_BIN"
python3 -m unittest discover -s blackbox -p test_accessory_feedback.py -v
```

All three tests passed with the exact SHA-256 donor, including regenerated byte-identical CSV snapshots. The isolated tests include artificial boundary/retained states and do not constitute a patched-configuration or hardware test. No actual bench signal identity or timebase has been established here. The 7427 and 7060 projects are untouched.

Follow-up: [shared diagnostic item manager, reporting and aging](diagnostic_manager.md) verifies $053B4C, $060DA8, the complete item database, readiness and shutdown aging. Next: upstream per-monitor admission and remaining auxiliary-output producers.
