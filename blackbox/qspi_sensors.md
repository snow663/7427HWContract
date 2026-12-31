# OS 16263425 · QSPI input-to-sensor map

**Eight input bytes are independently identified through the factory Mode 01 PID formatter.** Five more active input roles are linked to decoded factory DTC paths, with one alternate fuel-level input. Four adjacent bytes feed a conditional average. The separate state gates and compensation paths are recorded without inventing physical pin or IC assignments.

This extends the [QSPI inventory](qspi_inventory.md), using the same exact [512 KiB donor](reference.json). The physical service number 16250279 has not yet been read and matched. All locations here are for OS 16263425 only; the short RAM operands are sign-extended by the CPU, and the emulator aliases their low 24-bit addresses. No on-vehicle measurements are implied.

## Method: use the stock diagnostic formatter as a semantic anchor

The factory parse at $04F3D8 admits modes 1–8. Mode 1 goes through the case at $04F3FA, checks its length and the supported-PID bitmap at $0087B6, saves the PID at $FFAD1C and schedules response item $22. The response path at $0431C8 stages $41, echoes that PID and calls $0634C4 with D1=0 (current rather than freeze-frame data).

The helper at $060554 binary-searches four-byte records at $021676, then $0634C4 calls the standard-PID case decoder at $030A18. Its jump table at $0231C4 maps the record index to the individual formatter. The separate branch for higher indices is outside this investigation. The return value is a **width class**, not a byte count: 0, 1, 2 select 1, 2, 4 response bytes in the caller at $0431EA–$04325E.

The supported bitmap is `BF BF B9 94`. PID $13 reports $33 (oxygen sensor locations; two-bank format), so $14/$15 describe bank 1 sensors 1/2 and $18/$19 describe bank 2 sensors 1/2. These meanings follow [SAE J1979, April 2002, Appendix B](https://law.resource.org/pub/us/cfr/ibr/005/sae.j1979.2002.pdf), used as a diagnostic semantics reference, not as the source of any Black Box addresses.

The [verifier](qspi_sensors.py):
1. Checks the complete donor SHA-256 and the relevant instruction encodings, PID table and DTC records.
2. Boots the unmodified image with the existing [offline peripheral model](reset.md#hardware-model). Initial responses are unchanged. After boot, the model starts each completion with a zeroed RX queue and supplies a chosen byte only at the actual subsequent periodic descriptor's RX entry. The factory QSPI-completion handler copies the result into RAM. No raw input RAM is written directly by the host during these full trials.
3. Advances 48 modeled rounds, verifies exactly 48, 24 and 2 completions of the three periodic groups, verifies the entire 27-byte raw buffer and checks that the ROM remains unchanged.
4. Runs the original Mode 01 formatter separately on a copy of the idle RAM for every advertised PID (plus the support bitmap). Each formatter starts from the same snapshot. Only diagnostic data bytes are captured, not simulated VPW frames.
5. Compares all returned PIDs and 27 selected internal RAM fields with the baseline.

The trial matrix has one zero-input baseline, 27 independent $80 stimuli, eight additional stimuli for the identified PID inputs ($40 except $60 for TPS, whose learned offset is $40), a repeated supply-candidate control, and a combined supply-candidate/fuel-level experiment. There are eight further isolated checks of the gated four-byte average, with its synthetic enable set only in those tests.

## Independently identified inputs

The first four responses are direct ADC-like oxygen signals. The other four pass through application processing before formatting.

| QSPI raw address | PID | Role | Representative read PC | Related application RAM | Data with raw $80 |
|---|---|---|---|---|---|
| $FF99BB | $18 | O2 B2S1 | $03113E | $ABD6, $9B16 | $6F $80 |
| $FF99BC | $14 | O2 B1S1 | $0310F4 | $ABD7, $9B18 | $6F $80 |
| $FF99BD | $19 | O2 B2S2 | $03116A | $ABD8, $ABDA | $6F $FF |
| $FF99BE | $15 | O2 B1S2 | $031118 | $ABD9, $ABDC | $6F $FF |
| $FF99C5 | $11 | Throttle position | $04FDD8 | $A96C, $9C9C | $5A |
| $FF99CE | $05 | Engine coolant temperature | $038A2A | $A967 | $39 |
| $FF99D0 | $0F | Intake air temperature | $03897A | $A968 | $39 |
| $FF99D3 | $0B | Manifold absolute pressure | $038CA4 | $9CA8, $A96A | $39 |

For the two downstream oxygen PIDs the formatter contains a donor-config-dependent bank selector ($00B022/$00B023/$00B025); the raw mappings above are for the actual donor configuration. Sensor identity is at the software/PID boundary, not a physical channel or connector pin assignment.

### Arithmetic recovered

Let `x` be the unsigned eight-bit QSPI result. All divisions below are integer floor on nonnegative quantities unless stated otherwise.

- **Narrowband O2:** First PID byte = `floor(33*x/38)`. Standard diagnostic units are 5 mV per returned count. The $80 experiment therefore reports 0.555 V. The upstream second byte is the bounded $9B16/$9B18 value shifted right by four; the downstream second byte is $FF (trim unavailable for that sensor). The factory also has a distinct two-channel rear-sensor correction/filter and two-channel front-sensor correction path around $03A900–$03AD9A.
- **TPS:** At $04FEF0–$04FF0E, `A96C = min(255, floor(max(0,x-high_byte(9CAC))*ROM[851E]/64))`. $00851E is $5A (90); $9CAC is the learned offset state, not a calibration constant. The baseline replay offset is $4000. The Mode 01 case at $031094 returns the calculated byte, so $80 gives $5A or about 35.3% by standard PID scaling. Do not assume the same offset for a running vehicle.
- **IAT and ECT:** $038998 and $038A48 index the same 256-element byte conversion table at $022740, writing $A968 and $A967 respectively. The alternate table at $022640 is selected by $A974/$A973. Mode 01 applies `max(0,floor((3*internal-2)/4))`. At $80, table output is $4D, PID output $39 (57 decimal, 17 °C with the standard −40 offset). The firmware's operational fallback and additional temperature variables are separate from this reported value.
- **MAP:** $038CB6 saves the raw count to $9CA8 on the observed path, then calculates a separate word at $A96A: `floor((x*0x1D32+0x33178)/0x63)` on that same path. The Mode 01 case at $030F2E publishes `floor((94*x+0x0A48)/255)` kPa from $9CA8. At $80 the returned value is 57 kPa. The theoretical diagnostic result spans 10–104 kPa for x=0–255; this is not an independently measured sensor voltage or calibrated transfer curve for the pictured module.

The full single-byte sweep keeps all other modeled periodic RX bytes at zero. It demonstrates *causal sensitivity* in the chosen quiet state, not complete isolation for arbitrary running conditions.

## Further sensor roles from factory DTC paths

The literal diagnostic number table is indexed at $021FCE + 4×index. $0534B0 reads its 16-bit code and writes it into a diagnostic output object. $053B4C sets a fault state; $060DA8 clears it. This independent mapping avoids assigning physical roles from numerical patterns alone.

| Raw address | Role indicated by DTC | Static chain | DTC |
|---|---|---|---|
| $FF99CA | Knock-sensor monitor signal | $05D972 → filtered $9D6A and $9D68; $054102 compares $9D68 with stored baseline $9D67; $054154 calls fault setter with index $2E | P0327 |
| $FF99CC | Fuel-tank pressure | $038EAC computes $9CA6 = x × 100 − $1E00 (16-bit signed representation); threshold branches $028F1E–$028FA2 select indices $3F/$40 | P0452/P0453 |
| $FF99CD | EGR position feedback | $040E8A and $040ED8 read the raw value; position fault flags $AD3A/$AD3D among the monitor state; $041108/$04112E set indices $36/$37 | P0404/P0405 |
| $FF99CF | Transmission fluid temperature | $03D3A0 copies to $A323 then conversion at $03D3B6/$03D3C8 to $A324; $052B20/$052BCC read the raw mirror; $052B6A/$052C16 set indices $55/$54 | P0713/P0712 |
| $FF99D2 | Fuel level (selected) | $0484FC reads value, stores $A8CA and compares with range; $048546/$0485A4/$048616 select $42/$43/$41 | P0462/P0463/P0461 |
| $FF99D4 | Fuel level alternative | $0484F6 replaces the $99D2 read when ROM[$00E73F] is nonzero; this donor has zero | Same codes |

These five active roles and the alternate input are **static diagnostic-path identifications**. The quiet replay need not enable each diagnostic monitor or set a DTC. The raw-to-RAM sweep provides additional dynamic evidence for the knock filter, fuel-tank-pressure conversion and TFT mirror. The EGR and fuel-level paths have state-dependent gates. In the single $80 fuel-level trial $A8B2 changes from $16B6 to zero. With $99C7 also at $80, adding $99D2=$80 changes $A97F from $00 to $FA relative to the matched $99C7-only control. This verifies a gated fuel-level consumer, not a measured fuel level. DTC index $53 (P0711) is recorded in the table as context for the TFT state checks.

The code meanings are compared with published GM diagnostic descriptions: [fuel tank pressure and fuel level](https://gsi.ext.gm.com/gmspo/mode6/pdf/2007/07%20GRP05_All%20Transmissions.pdf), [transmission fluid temperature](https://gsi.ext.gm.com/gmspo/mode6/pdf/2006/2006trans6_c%20.pdf), [knock monitor](https://gsi.ext.gm.com/gmspo/mode6/pdf/2009/09OBDG13%202-Mode%20Hybrid%20Diagnostics.pdf) and [EGR-position monitor](https://gsi.ext.gm.com/gmspo/mode6/pdf/2014/14OBDG04%20Engine%20Diagnostics.pdf). These documents establish the code families only; later model-year monitor thresholds are not imported into this ROM map.

## Remaining inputs

- $FF99C1–$FF99C4 form a four-sample set in the first periodic group. Each preceding TX word is $0090 (command byte $33). The gated block at $051208 averages the four unsigned values as `(sum+2)>>2` into $A372, repeats the mean for the $AFD6 error calculation and enters a bounded control update. The enable byte $ADB2 is zero in the quiet run. The verifier explicitly enables the block **only in an isolated test** and checks eight sample combinations, including individual contributions, rounding and full scale. A single sampled physical input is plausible, not proven.
- $FF99C6 and $FF99C7 each drive a hysteretic latch ($9D50 and $9D51). The donor thresholds at $00C4E2/$00C4E3 are $32/$28. $FF99C8 drives $9D52 with thresholds $59/$47 at $00C4E4/$00C4E5. Each one-byte $80 stimulus independently sets its own latch.
- $FF99C7 is a particularly strong **supply-voltage candidate**, not yet a confirmed physical identification. It is repeatedly compared against voltage-like thresholds, mirrored in $A327, filtered into $9D3C and used to address two compensation tables at $00AF5A and $00AF78 after clamping to $2D–$AF; these publish $A792 and $80B6. At $80 the single-byte trial changes $9D3C from $0000 to $7F3A, $A792 from $0950 to $0BA5, and $80B6 from $00C1 to $0036. It also changes the monitor-status and auxiliary-input-status PID replies; these may be downstream state effects rather than a direct voltage report. The associated physical power input(s) and scaling need independent confirmation.
- Six bytes have no individual role admitted in this pass: $FF99BF, $FF99C0, $FF99C9, $FF99CB, $FF99D1, $FF99D5. Absence of a change in the selected quiet-state results is not proof of an unused input. Find indexed, conditional and nonquiet consumers before assigning them.

The [channel map](qspi_sensor_map.csv) records every raw destination, queue entry, literal preceding and simultaneous TX word, programmed command byte, evidence class and consumer. The preceding word is included because the external protocol could be pipelined; no transmitted byte is declared a physical ADC channel number without a capture. $FF99C1–$FF99C4 sharing a preceding command illustrates why queue entries must not simply be counted as distinct sensors.

## Reproduce

```sh
export BLACKBOX_BIN=blackbox/private/BlackBox_512KiB_16263425.bin
python3 blackbox/qspi_sensors.py "$BLACKBOX_BIN" --static-only
python3 -m unittest discover -s blackbox -p test_qspi_sensors.py -v
python3 -m pip install unicorn==2.1.4
python3 blackbox/qspi_sensors.py "$BLACKBOX_BIN" --jobs 4
```

The standard-library checks compare the static reports and snapshot consistency without requiring an emulator. Full replay checks the [trial matrix](qspi_sensor_stimuli.csv) against the saved snapshot and the eight independent PID formula checks at two amplitudes. Use `--emit` with a new directory to generate fresh evidence; avoid overwriting the checked-in reports without review.

Other evidence: [PID dispatcher map](qspi_pid_dispatch.csv), [diagnostic numbers](qspi_dtc_links.csv), [previous QSPI launch inventory](qspi_inventory.md). The [voltage compensation and command-bank follow-up](actuator_path.md) now verifies the two compensation curves over every raw byte value and traces two early-engine one-shot events into eight indexed CS4 register words. The physical voltage scaling and injector ASIC identification remain open. Next, identify the gated average's feedback/actuator consumers and the normal running command-generation paths, then link physical board nets with the independently verified software roles.

The [reference-event follow-up](engine_reference.md) also identifies a separate reference-triggered QSPI transaction supplying fast MAP/TPS at $99D7/$99D8 and checks the processing within three cold-boot runs.

The [airflow follow-up](airflow.md) maps MAF separately: four captured CS4 words feed a frequency conversion, the ROM $C440 lookup and PID $10. This is not an additional QSPI sensor byte. It also ties IAT $A968 through $9C92 to the absolute-temperature divisor $9C94.

The [transient-fuel and oxygen-feedback follow-up](transient_fuel.md) connects the front oxygen sensor streams to the ordinary two-bank feedback worker, verifies the integrated trim PID dispatch and rear-sensor filter/bias application with learning inactive. Physical sensor calibration and active rear learning remain open.

The [spark-control follow-up](spark_control.md#the-counter-driven-retard-path) independently traces the CS4 $8070 count-based retard and slow severity paths; keep this separate from the $99CA knock-monitor diagnostic byte until physical correlation is available.

The [adaptive idle follow-up](idle_adaptive.md) links the filtered TFT word $A31A to a minimum desired-RPM latch, and the raw $99C7 voltage code to a time-qualified target-speed increase. Physical sensor units are still subject to bench measurement.
