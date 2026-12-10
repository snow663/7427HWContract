# Batch 38 — Resident transmission inputs, ratio and temperature

Baseline `2d61c08`. This batch adds 490 instruction starts across 12 modules. It covers the remaining seven producers in the eight-call $AE85 resident input prefix, the capture and gear-ratio helpers, and the three Slot 04 temperature routines that feed the selectors and class lookup. The $F781/$F64E service calls retain their previous boundary.

| Factory scope | Reviewed behavior |
|---|---|
| $AEA4–$B00F | Sample switches and ports, decode range with independent hold masks, and publish turbine/output capture records inside separate interrupt-mask windows. A changed count triggers a fresh capture read. |
| $B018–$B083 and $C483–$C4E4 | Filter the request ADC, decode the candidate through $B084 and condition publication on entry age. Derive four selectors in their individual manual/performance/hot priority order. |
| $B1F0–$B2C8 | Filter speeds and slip, select live, retained or fault-estimated output speed, apply bias and rounding, and preserve the reverse/forward gear-ratio selection. |
| $B2C9–$B318 | Divide the selected operands with the literal zero-numerator swap. Apply signed temperature hysteresis and retrieve both gains using the current saved class. |
| $C8D6–$C969 and $C9C0–$C9F6 | Convert and filter the Slot 04 transmission-temperature coordinate, maintain the hot and cold classifications, and update the separate coolant-hot input. |
| $E58C–$E5CE | Maintain the capture record with wrapped count/timestamp arithmetic, a caller-supplied reload and a return value that depends on timeout and count history. |

## Significant findings

- **SF-149.** When the turbine count changes across the reads, the routine rereads the capture but saves the original count plus one. In the native witness, input samples seven then twelve produce a stored count of eight. The ordered C/ROM comparison also exercises changed output counts on both board capture sources.
- **SF-150.** With unchanged count and timeout two, $E58C returns one while retaining the saved speed $1234. The following call returns zero and clears the speed as the timeout expires.
- **SF-151.** Pattern debounce compares the age on entry. A stable candidate with age one and limit two increments to two while the old request remains published. The following call publishes the candidate.
- **SF-152.** If two right shifts reduce the selected numerator to zero, $B2C9 executes XGDX before FDIV. This makes X zero and stores $FFFF in the speed-ratio word $00F9.
- **SF-153.** Temperature class can retain its history at the same input. At temperature byte $20, old classes zero and one remain distinct. Old class two falls to one. Gain bytes $0153/$0154 are selected after that decision.

## Verification

The new differential passed 6,416 cases across the $AE85 input prefix and its producers. It compares ordered byte and word publications, interrupt-mask operations and the instruction-counted delay calls. Coherent sample changes exercise both count-change reread paths. Directed native cases verify capture return values, pattern-age publication, the zero-divisor ratio and class history. The Slot 04 differential passed 4,191 cases and reached all 82 new temperature starts. The combined traces reached all 490 newly admitted starts.

The coherent fixture does not establish physical capture timing, target bus timing or sensor calibration. The service routines called after the resident input prefix remain open.

**Checkpoint.** Trace $F781 and $F64E through the $AE85 service tail, grouping the related serial lifetime and status publication routines exercised by the same replay.
