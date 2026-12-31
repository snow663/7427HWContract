# Reference events, speed calculation and running command bank

Scope: exact 512 KiB OS 16263425 donor in [reference.json](reference.json), not yet matched against the physical service-number 16250279 unit. All addresses are ROM file offsets or low 16 bits of RAM/peripheral addresses in the `$FFxxxx` region. Device identities and pulse units are not assumed from software alone.

## Reference-event chain

| Address | Observed role |
|---|---|
| $040168 | Application vector 90 ($5A) |
| $056B90 / $056BC6 | Interrupt wrapper and indirect dispatch |
| $0614B0 | Channel 10 event handler; compares TPU parameter byte $FFFFA1 with previous $9D7F |
| $0614FE / $0655AA / $063B76 | Submit fast sensor transfer descriptor $FF99A4 |
| $05EB86 | QSPI completion; worker event at $99B4 |
| $066202 / $06491A | Wait for the event |
| $0575D0 | Reference-synchronous engine worker |
| $053C9A | Engine-period and speed computation |
| $05E61E | Fast MAP/TPS processing |
| $033DD0 | Air-charge candidate computation |
| $065AEA / $05CA0E | Startup gate and phase/selector processing |
| $0440A2 / $05BE48 / $02F0F4 | Early and normal command paths |
| $0632CC / $0632F4 | Normal indexed command processing and CS4 word write |

The channel handler tests the measured period at $FF8082 against $9A9C. If too short, it clears the channel-10 interrupt enable ($FFFE0A bit 10) and sets $B490. The common handler acknowledges the channel-10 interrupt flag at $FFFE20 bit 2. A changed parameter byte, not just a pending interrupt, is required for the normal path.

The initialization at $066C4C–$066C72 creates a descriptor separate from the periodic sensor groups. Its TX data at $022E8A is three words `0018 0028 0000`; command bytes `30 30 31`; configuration $023A6A, SPCR0=$A015 and SPCR2=$8200. After skipping one entry, the low bytes of the remaining two RX words reach $99D7 and $99D8. $05E61E converts them to fast MAP $A96A and fast TPS $9C9B. Raw MAP also reaches $9CA8. With voltage latch $9D51 set, the MAP integer calculation is:

```
fast_map = floor((raw_map * 0x1D32 + 0x33178) / 99)
fast_tps = min(255, floor(max(0,raw_tps - high_byte(RAM[$9CAC])) * ROM_byte[$851E] / 64))
```

The latter donor multiplier is 90. The learned offset and MAP fallback state remain important. This is a second, reference-synchronous path alongside the previously verified periodic MAP/TPS processing. The actual external IC and SPI channel numbers still need hardware confirmation.

## Engine speed and run qualification

Startup $0669FE computes $9ABC = floor(48 / ROM[$A9CA]); this donor has eight cylinders and $9ABC=6. $053C9A copies $FF8082 to $9ACE, increments event count $9A9E (saturating), increments the byte $9AD1 and, after at least two references, computes:

```
speed_9A94 = low16(floor(RAM[$9ABC] * 0x109999 / period_8082))
pid_0C     = floor(speed_9A94 * 25 / 32)
rpm        = pid_0C / 4
```

PID $0C is independently executed through the actual factory current-data formatter, not calculated only by the host. Internal scale is approximately 5.12 counts/RPM. The period is a raw register count, not verified microseconds. If there are four equally spaced reference events per crank revolution, the implied nominal tick is approximately 84,992 counts/s; that is a conditional inference, not a hardware measurement.

The helper also updates an eight-word period history at $9ABE–$9ACC using $9ABA, stores $FFFF while the initial reference count is insufficient, and accumulates a saturating sum at $9A8A. With $B490 active, the helper clears the count, uses the calibration word at $A9A2 as a fallback and increments the saturating fault counter $B48E.

The periodic task $04D18A clears the event byte $9AD1 and maintains saturated event age $9AD0. When no reference arrives, it clears valid count once age exceeds 59. While at least two references remain valid and the elapsed estimate floor(age * 5312 / 5) exceeds the last period, it recomputes speed using that longer interval. If count is invalid and $B490 is clear, speed becomes zero. The isolated timeout matrix tests these branches without treating scheduler rounds as physical milliseconds.

Run latch $9A96 is qualified by the voltage latch $9D51, speed threshold ROM[$A9B6]=$0800 (approximately 400 RPM), reference qualification counter and an ECT-dependent threshold at $A9B8. Running is retained until the voltage gate fails or speed falls below ROM[$A9B4]=$0200 (approximately 100 RPM). The event worker also uses phase state $AEC8 and event row $AEC4 (eight possible selectors). This is not yet a mapping of hardware cylinder numbers or firing order.

## Normal command path

The previously mapped startup events add one common quantity to all eight CS4 words. The normal path $02F0F4 instead calculates individually published words. It requires the run and phase latches ($9A96 and $AEC8); otherwise it follows the state-clear path, including a call to $064806.

Static upstream tracing (not yet exhaustive replay): $033DD0 calculates a speed-density candidate from current MAP $9CA0 and speed $9A94. It bounds MAP to $1000–$5000 and speed to $0800–$6800 for the grid indices, uses a word grid at ROM $800C with $1A-byte stride via $06536C, and multiplies the grid result by actual MAP before dividing by $60 and $9C94 to produce $9B74. A second candidate uses period $8082 and $9CD4 with factor 12 and divisor $27D7 to produce $9B50. Conditional selection/filtering and the barometric bound feed the $9B54 producer. Do not yet label those candidate values in mass units or claim all blend modes are known.

At $02F0F4, the upstream common quantity is formed as `min(65535, floor($9B54 * 5120 / $9B8C))` into $9AFA (zero divisor produces $FFFF). Event-indexed history at $9AE4 is scaled by $B4AE / 2048. The transient path $03FD1C and delta path $05AC6C produce terms $9AF4 and $9C34; their saturating sum $9AFC is scaled by bank factors $9B1E/$9B20 into $9AF6/$9AF8. ROM $B3DA maps channels to the appropriate bank quantity; $0637DA optionally applies individual trim words $B476+2*i / 2048 when $9D4A is clear. The resulting demand words are $9AFE–$9B0C. A separate supplemental term $9AE2 may be formed from $9B50 or $9B52 after count qualification. These upstream branches are static leads for the next detailed pass.

### Independently checked publication, $02F2EE–$02F928

- If $B4AE is zero or $9D48 is 2, clear every mirror and bank word.
- Otherwise select one of two eight-row schedules (ROM $B3F6 or $B436, selected by $A796), indexed by $AEC4. A nonzero mode other than 2 clears even-numbered channels; the scheduled odd channels remain eligible. The individual inhibit bytes $A798+i clear selected inhibited channels. Unselected channels retain their old words.
- For each selected, enabled channel, scale demand: `q = min(32767, floor(demand[i] * 5312 / $A792))`. Store q at $9AD2+2*i. This is the same voltage-gain word verified in [actuator_path.md](actuator_path.md).
- At $0625DC, for 0 < q < ROM[$AF36] (=212), signed interpolated correction from word table $AF38 is added to q and bounded to 0–32767. The index is floor(min(q,255)*256/17), with fractional signed interpolation rounded to nearest magnitude.
- At $0632CC, if 0 < corrected < ROM[$AF32] (=85), substitute ROM[$AF34] (=85) and set $A78E=1; otherwise clear the flag. $0632F4 writes the resulting indexed word to $FF8020+2*i.
- If the index equals $AEC4, add the published word to the 32-bit wrapping counter $A7B4. This identifies the producer of the previously mapped consumption calculation at $05FD18.
- The separate supplemental publication uses source ROM[$B3E4+$AEC4] and target ROM[$B3EC+source], subject to inhibit and mode. It scales $9AE2 with the same voltage gain and nonlinear correction, but does not apply the ordinary 85-word floor. It adds the corrected word to the existing bank[source] word and writes the capped unsigned word sum to bank[target]. This is a distinct write, not an assumption that all channels share one final command.

The exceptional limit is $7FFF. A cropped disassembly falsely displayed $AAAA for an incomplete immediate operand at $02F41E; the original bytes are `30 3C 7F FF`. Likewise an incomplete absolute call decode was corrected against the original bytes at $02F976 (`4E B9 00 06 48 06`). Use complete operand buffers for subsequent disassembly.

## Evidence

[engine_reference.py](engine_reference.py) verifies the exact ROM digest, executes the original instructions through the existing CPU32 replay model, and compares observed behavior against separate integer and state-transition models.

| Report | Independent checks |
|---|---:|
| [Short-pulse curve](engine_short_pulse.csv) | 262 input words, full low range plus boundaries |
| [Publication matrix](engine_publish_matrix.csv) | 384 cases across selector, schedule, mode, inhibits, voltage and enabled state |
| [Reference timeout](engine_timeout.csv) | 144 isolated event-age/fallback cases |
| [Cold-boot reference events](engine_reference_events.csv) | 42 events across three separate unmodified cold boots |

The cold-boot test supplies modeled peripheral input rather than forcing the running latch or command gain. After 18 modeled scheduler rounds, the host provides the period register, TPU parameter byte and interrupt event; the real QSPI completion path receives synthetic MAP/TPS data. The periodic response gives raw $99C7=$80, allowing the stock voltage latch and gain calculation to operate. The first event records speed zero; the second yields the calculated speed. The fifth reference followed by its periodic round qualifies the run latch; the sixth reference enters normal running publication. All three boots produce nonzero normal bank writes and 9 independently checked publication passes each.

| Period register | Internal speed | PID $0C | Display RPM |
|---:|---:|---:|---:|
| 1000 | 6527 | 5099 | 1274.75 |
| 2000 | 3263 | 2549 | 637.25 |
| 425 | 15358 | 11998 | 2999.50 |

The saved event snapshots include the actual bank writes from the checked publication region, mirrors and current bank, plus upstream state words to seed further investigations. They do not include every other early-event write in the ordered publication column. The emulator does not reproduce electrical signal quality, TPU microcode, physical sensor transfer functions, real timer tick rate or injector drive electronics. The normal bank's address, gate, channel ordering and arithmetic are verified at the CPU instruction level only. The donor remains unmodified and private.

```sh
export BLACKBOX_BIN=blackbox/private/BlackBox_512KiB_16263425.bin
python3 -m pip install unicorn==2.1.4
python3 blackbox/engine_reference.py "$BLACKBOX_BIN"
python3 -m unittest discover -s blackbox -p test_engine_reference.py -v
```

Use --emit with a fresh directory to generate separate reports.

## Next investigation

Trace the complete $9B54 air-charge producer, blend/fallback flags, $9B8C normalization and $B4AE scalar producers; verify them with measured input sweeps and normal scheduler replay. Then follow $03FD1C/$05AC6C transient terms, individual trim updates, spark command and timing-register paths. Keep physical pin assignment and unit conversion separate until passive capture identifies the actual CS4 device.

The [airflow follow-up](airflow.md) resolves both charge estimators, the hybrid predictor and adaptive correction, the barometric limit, the final divisor calculation and the $B4AE gate. It verifies the MAF PID with nonzero synthetic capture pairs and replays 54 complete reference events. Upstream mixture/enrichment and the $ACE5 state producer remain open.

The [fuel-control follow-up](fuel_control.md) resolves the upstream normalized mixture and enrichment calculation, deceleration-request timers, and the stock theft-deterrent fuel-enable state producer observed during modeled boot.

The [transient-fuel and oxygen-feedback follow-up](transient_fuel.md) resolves the upstream command and eight-channel film/demand-history recurrence, and maps the ordinary bank correction through PIDs $06–$09. Physical injector identification, timing and units remain open.

The [spark-control follow-up](spark_control.md) traces the event-time ignition worker at $0575F4 → $042B76, separate from the periodic spark calculation. It checks the reference-phase latch, ordered CS4 timing and interval writes, and Mode 01 timing PID during 54 modeled reference events. Physical distributor phase, dwell and electrical output remain to be measured.

The [idle-controller investigation](idle_control.md) uses the verified internal RPM scale to identify $A27E as target speed and $A286 as signed actual-minus-target error, then verifies the separate idle-air and spark-correction paths.
