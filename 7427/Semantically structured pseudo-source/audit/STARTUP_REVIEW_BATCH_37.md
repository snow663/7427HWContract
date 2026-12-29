# Batch 37 — Scheduled input reactions and Slot 04 monitors

Baseline `383734e`. This batch adds 659 instruction starts across 32 modules. The normal even scheduler path calls $AE85 from $7A14. The $AE85 input pipeline calls $B089 at $AE8B. All four requested reaction bodies run within $B089. Slot 04 supplies common input observations and alternates coolant and transmission-temperature observations, so its scheduled diagnostic group is included.

| Factory scope | Reviewed behavior |
|---|---|
| $AE85–$AEA3 | Preserve the order and return addresses of eight resident input calls and the two service-tail calls. The normal scheduler resumes at $7A17. |
| $B089–$B0E3 | Run the range and request observations, then $E6F5, $E5CF, $E60B and $E5F1 at their native points. Update the decoded range and request selector in order before continuing the $AE85 pipeline. |
| $E5CF–$E62C and $E6F5–$E716 | Test the corresponding live, enable and complemented alternate bits. Preserve the separate primary-reaction bit stores at $0098 and the supply reaction at $0099.3. |
| $E7C7–$E904, $EB81–$EC2C, $ECCC–$ECFE and $EF2B–$EF87 | Cover the adjacent TPS, range, VSS, engine-speed, output-speed, request-pattern and turbine-speed monitors. Preserve their first-good recovery, signed word magnitude, thresholds and timed recovery. |
| $7AC7–$7B02 and $C8B1–$C8D5 | Run the common diagnostic group, then reread phase bit 4 for the alternating temperature group. Preserve the four reserved RTS calls and the final independent $006F load-status updates. |
| Slot 04 diagnostic bodies | Cover the coolant, transmission-temperature ADC, barometric ADC, battery and solenoid monitors called by the two entry routines. |

## Significant findings

- **SF-144.** The four reactions execute in the order $E6F5, $E5CF, $E60B, $E5F1 within the normal scheduled transmission input pass. The native witness returns through $B0E3 and $AEA3 to $7A17 with the original stack pointer.
- **SF-145.** The supply fallback at $E5F1 tests byte $0100 when $0086.7 is clear and the explicitly enabled supply term is zero. The directed $0001 word qualifies the fallback and $0100 does not. The diagnostic analysis now identifies the correct byte.
- **SF-146.** A range reaction writes $88 to $00A2 before the request selector. With request $A4, the fixture writes $A1 by XOR when the illegal-request override is clear. It writes $A9 when that override is asserted, preserving the upper nibble.
- **SF-147.** Slot 04 reads phase after its common observations. A fixture change during the common group can redirect the subsequent temperature group. Phase bit 4 clear selects the coolant monitor pair. Set selects the transmission temperature ADC pair.
- **SF-148.** The negative output-speed difference uses the N flag and literal byte negate/borrow sequence. Recovery of the engine-speed and turbine-speed faults is timed. TPS and request observations instead have separate first-good paths.

## Verification

The Slot 04 differential passed 4,191 C/ROM cases, reaching 314 starts in this batch. The new host fixture compared the ordered byte writes of the four legacy C reactions, $B089 and its eight directly called monitors against BMHM for 5,306 cases. This includes admitted and frozen paths, retained counters, comparator boundaries, alternate masks and selector priority. Native scheduled replay verifies the $7A14 and $AE85 call frames, the supply byte witness and the range-priority witness. Together the recorded traces cover all 659 new starts.

The other $AE85 callee bodies, the actual service-tail data exchange and physical sensor or actuator response retain separate scope. The byte-write differential leaves platform placement and bus timing open.

**Checkpoint.** Follow the other $AE85 resident input producers for range patterns, speed ratio and transmission temperature classification.
