# OS 16263425 · Voltage compensation and eight-channel command bank

**Recovered:** the QSPI supply-voltage candidate reaches two independent compensation curves, three computed words, and two gated events that add a compensated quantity to each of eight external-bus register words. This is the first verified bridge from an analog input candidate to this command bank. The shape and early-engine gating of these paths are consistent with injector flow/time and priming compensation; the physical ASIC, time units, individual output assignments, and normal running pulse-width path are not established.

This applies solely to the SHA-256-identified [reference donor](reference.json), not automatically to service number 16250279. See the [QSPI input map](qspi_sensors.md) for the raw acquisition and diagnostic evidence.

## CPU-side peripheral selection

Application SIM initialization at $04FF5C–$0500F0 programs the following values. Both branches of the signature check at $050094 were executed in isolation, with fixture memory at $094000.

| Register | Write PC | ROM source | Value |
|---|---|---|---|
| CSPAR0 ($FFFA44) | $04FFE4 | $0232B2 | $0ACF |
| CSBAR4 ($FFFA5C) | $050034 | $0232CE | $FF80 |
| CSOR4 ($FFFA5E) | $05003C | $0232D0 | $5BE0 |

The applicable SIM interpretation is in Motorola's [MC68332 user manual](https://www.nxp.com/docs/en/user-guide/MC68332UM.pdf), §§4.8.1–4.8.2 and D.2.23–D.2.28. The CS4 field of CSPAR0 (bits 11:10) is binary 10: **8-bit chip-select port**. CSBAR4 gives the aligned base $FF8000 with a 2 KiB window ($FF8000–$FF87FF). CSOR4 decodes to asynchronous, upper-byte selection field, read/write, address-strobe timing, external DSACK and supervisor-space access. The BYTE field has significance for 16-bit ports; the CPU's word instructions do not imply a physically 16-bit peripheral connection. This is the MC68332-compatible SIM interpretation, not a measurement of the actual custom MCU's external cycles.

Consequently, the bank below belongs to the configured CS4 aperture, distinct from the CS6 VPW interface at $FF9000 and from the internal QSPI module. On the board, the CS4 route and its external data/acknowledge signals are useful passive tracing targets. The emulator maps the short-address region to simple fixture memory, not a modeled ASIC. Neither peripheral timing nor a pin-level response can be inferred from these executions.

## Two independent compensations

The input is the 8-bit QSPI result at $FF99C7, already linked to voltage-like thresholds in the [sensor investigation](qspi_sensors.md#remaining-inputs). The routines at $06040A and $0629EE run during initialization ($066B46 and $066B52), and both are called from $06357E ($063596 and $0635A8).

Both compute the same clamped, fractional table coordinate:

    x = clamp(raw, 45, 175)
    i = floor((x - 45) * 128 / 5)          # Q8, 10 raw counts per table step
    T = TBLU.W(table_base, i)             # unsigned rounded 16-bit interpolation
    gain = max(1, min(65535, T_AF5A * ROM16[AF58] / 2048))
    secondary = min(65535, gain * ROM16[AF32] / 5312)
    offset = T_AF78 * ROM8[AF76] / 2048

All divisions here truncate for nonnegative operands. Table interpolation uses the CPU32 table-instruction semantics implemented by the existing replay model (rounded signed difference); the calibration axis is in **raw counts**, not assigned volts. The endpoint has index 13 with zero fraction; no extrapolation is required. Arithmetic has been checked on all 256 possible raw byte values.

| Calibration location | Contents or role |
|---|---|
| $00AF58 | $0BA5 (2981), first curve scalar |
| $00AF5A–$00AF74 | 14 unsigned word points, $0666 to $0848 |
| $00AF32 | $0055 (85), secondary scalar |
| $00AF76 | $50 (80), second curve scalar |
| $00AF78–$00AF92 | 14 unsigned word points, $1364 to $0464 |

| Destination | Write PC | Role established in code |
|---|---|---|
| $FFA792 | $06045A ($060452 if zero) | Divisor in both event conversions; nonzero |
| $FFA790 | $060472 | Derived secondary word; consumers not resolved |
| $FF80B6 | $062A30 | Second curve, written directly to CS4 window |

Representative exact replay values (decimal):

| Raw | Gain $A792 | Secondary $A790 | CS4 $80B6 |
|---:|---:|---:|---:|
| 0 or 45 | 2384 | 38 | 193 |
| 125 | 2981 | 47 | 56 |
| 128 | 2981 | 47 | 54 |
| 175 or 255 | 3085 | 49 | 43 |

The [complete input sweep](actuator_voltage.csv) records every clamped coordinate, both interpolation results and all three output words. The falling $80B6 curve resembles voltage-dependent injector opening-time compensation. The inverse gain conversion below makes the same fixed event quantity produce a larger bank increment at the low end of the voltage candidate. Both observations are consistent with the hypothesis, but do not establish volts, flow or time units.

## External command-bank event path

The two parent routines pass a quantity in D0.W into the same routine at $062A36. The first uses $AD42 and the second $AD64. Both use ECT operating byte $BE84 (normal/fallback paths at $038AB8–$038AE4) and pressure-related operating word $BE86 (derived from $9CA0 MAP with conditional filtering/fallback at $038D2C–$038D80). The latter behaves like an ambient/barometric pressure estimate; its exact semantics and scaling are not yet independently verified.

For each event:

    a = TBLU.W(AD42 or AD64, BE84 * 16)
    b = TBLU.W(AD2E, (max(BE86, 0x3400) - 0x3400) >> 3)
    if BE9A != 0:
        b = min(0x1000, (b * AC64) >> 11)
    intermediate = min(0xFFFF, (a * b) / 2048)
    delta = min(0x7FFF, (intermediate * 5312) / A792)

The lower clamp is explicit; there is no upper clamp on the pressure coordinate in these routines. Do not extrapolate arbitrary fixture values into physical pressure or assume the entire 16-bit input domain is valid. The test matrix uses chosen internal values to exercise the actual table logic, not specified atmospheric conditions.

| Parent | Local qualification | Intermediate RAM | Scaled delta RAM | Event bit |
|---|---|---|---|---|
| $05B468 | ($9D47 or $9D40) nonzero; $BE99 nonzero; $9D3E zero | $AC54 | $AC56 | $9D43 bit 6 |
| $05D0A8 | $9D40 nonzero and $9D3F zero | $AC58 | $AC5A | $9D43 bit 5 |

Each sets its own one-shot latch before table calculation ($05B490 writes $9D3E; $05D0BC writes $9D3F). The first also clears $BE99, $AC5C and $9D42. Either parent clears $BE98 if the other latch is already set.

The shared wrapper at $065698 calls the first only if $BE98 is nonzero, and calls the second regardless of $BE98, provided the bitwise intersection of $9D83 and $9D82 is nonzero. The outer wrapper $0659C6, called at $061F5A, masks interrupts and skips both when $9A96 is nonzero or $9D43 bit 3 is set. The same higher-level routine calls $05BF02 at $061F8A. That routine's $9D51-low path clears $9D40, sets inhibit bit 3, and conditionally clears the two one-shot latches if $9D4D is zero. This is further evidence of a power/start-state event, not the continuously operating engine fuel calculation.

### Shared publication routine $062A36

The exact donor word at ROM $00A9CA is 8. The same count minus one is published to CS4 $FF809A by startup at $0630D2. The startup routine also clears $809E and copies calibration words $AF94 and $AF96 into $80A2 and $80B2.

The two events call an additive bank update with this sequence:

| PC | Operation |
|---|---|
| $062A3A–$062A3C | Save SR, mask interrupts (IPL 7) |
| $062A44–$062A50 | Read $FF8096, clear word bit 15, write back (other bits preserved) |
| $062A56–$062A62 | Read ROM $A9CA, subtract one, begin count at zero |
| $062A68 | Add D2.W to $FF8020 + 2 × index |
| $062A6E–$062A74 | Increment and test index |
| $062A78 | Restore SR |

The eight addresses are $FF8020, $FF8022, $FF8024, $FF8026, $FF8028, $FF802A, $FF802C and $FF802E. These are **word additions modulo 65536**, not overwrites or eight independent calibrated event quantities. Saturation to $7FFF takes place in the callers, not in the bank helper; existing register values can wrap when added. The initial $8096 write always precedes the eight channel writes. Its bit-15 function is not known; do not label it injector enable/disable without hardware evidence.

Related static evidence: $05F4F6–$05F502 clears an indexed $8020 word and the corresponding $8180 word, then writes $01A9 to $8020 on a separate conditional path. $04CD2A–$04CD36 and $05F546–$05F552 clear and set $8096 bit 15 respectively. These are promising targets for mapping individual channel handling. A separate consumer at $05FD18 multiplies the wraparound $A7B4-$A7BA counter delta by $A792, divides by $14C00 and accumulates $A7B0, then calculates $A794. This is consistent with consumption accounting and the [reference-event follow-up](engine_reference.md) now identifies the indexed writer at $0632F4 as its counter producer. Physical units remain unresolved.

## Evidence and reproduction

[actuator_path.py](actuator_path.py) replays the original instructions with Unicorn 2.1.4 after verifying the full ROM SHA-256. It uses the existing CPU32 table-instruction exception model and compares results with a separate integer calculation. The tests seed representative state deliberately, without modeling a cranking engine or fabricating ADC responses in a full scheduler boot.

- Two SIM setup branches checked.
- 256 raw input values replayed through both voltage routines.
- 10 isolated bank updates with boundary deltas and two control words; guard words outside the eight-channel array stay intact.
- 60 caller-tail trials include zero, overflow and saturation cases.
- 360 whole parent invocations, with ECT, pressure, raw voltage and optional multiplier varied. Every trial compares intermediate/scaled RAM, event flag, and exact ordered bus-write addresses/values. The [event matrix](actuator_events.csv) preserves the inputs and results.
- 360 duplicate calls confirm that a latched event does not update the bank twice.
- 136 wrapper-gate trials check each input combination, bitwise AND rather than logical AND, both-parent ordering, outer inhibit logic and interrupt mask restoration.

The memory hook verifies IPL 7 on the bank writes. It observes effective CPU writes, not real bus transactions or output pulses. No firmware image is patched or uploaded.

    export BLACKBOX_BIN=blackbox/private/BlackBox_512KiB_16263425.bin
    python3 -m pip install unicorn==2.1.4
    python3 blackbox/actuator_path.py "$BLACKBOX_BIN"
    python3 -m unittest discover -s blackbox -p test_actuator_path.py -v

Without the donor/Unicorn, the standard-library tests verify the published CSV coverage and consistency. Use --emit with a fresh directory to regenerate reports for comparison.

## Next investigation

Follow producers of the gate state, the crank/reference timing, and the normal steady-state command path; inventory other CS4 register accesses and identify counters from readbacks and indexed pointers. Correlate $8020 and $80B6 with actual passive CS4 captures and physical output traces before assigning pulse-width units, cylinder order or ASIC identity. Separately, complete the unexplained QSPI-input consumers and closed-loop four-sample average.

The [reference-event follow-up](engine_reference.md) completes the normal publication path and reproduces the running-state transition from reset; the upstream air-charge selection and physical output assignment remain open.

The [spark-control follow-up](spark_control.md#cpu-side-hardware-command-map) verifies a second command sequence in the same CS4 aperture: angle-to-delay conversion, interval words and state-dependent timer/control writes. It also verifies the $8070 count-to-retard path. These are CPU offsets, not an external ASIC pin assignment.

The [idle position-output follow-up](idle_control.md#motor-command-and-hardware-boundary) establishes a separate CS2 output at $FFC002 (bits 3:2) driven by the periodic interrupt, rather than the CS4 injector bank. The GPIO/winding mapping is not established.
