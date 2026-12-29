# Batch 48 — Nonelectronic TCC and slow-slot outputs and diagnostics

Baseline `33705ff`. This review admits 962 rooted starts across 19 modules. The scope covers slot 1's BARO and nonelectronic TCC functions and the complete previously unadmitted instruction footprint of the shared slot C/D replay. The publisher of the nonelectronic TCC word is in slot D. The existing register-refresh, BARO coordinate, lookup, ADC, checksum and other shared helper reviews retain ownership.

| Factory scope | Reviewed behavior |
|---|---|
| `$7AAD–$7AB6`, `$C583–$C612`, `$C668–$C6BA` | Verify the slot 1 call order, separate ADC or MAP-derived BARO, and transmission BARO override/filter. The shared tail at `$C614–$C667` already owns the coordinate publications. |
| `$ADAA–$AE5B` | Qualify the nonelectronic option, load and speed windows, fresh lock-bit samples, TPS and RPM gates, distinct reloads and entry-zero lock admission. |
| `$7B44–$7B47`, `$CC35–$CC79` | Review slot C stopped coolant/O₂ seeding, stack sentinel, timer mask and masked board read-modify-write before register refresh. |
| `$7B48–$7B51`, `$CCC1–$CDF6` | Review slot D call order and AIR, purge, shared, lamp and nonelectronic TCC publication. |
| `$DBFB–$DC88` | Acquire MAT via the masked ADC pair, publish its display value and timed faults, then publish the selected control input. |
| `$DC89–$E1EB` | Review central monitor admission/cadence, signal and governor checks, EGR tests, engine feedback monitors, and pending/log/lamp transitions. |
| `$E1EC–$E285` | Preserve code-12 initialization, retained masked-bit scan, digit and repeat timing, and flash lamp output. |

## Significant findings

- **SF-198.** At `$ADAA`, a delay of one decrements to zero but the request stays released on that call. The next qualifying call entering at zero sets `$0089.5`. Below-upper qualification failure reloads `$515E`. Low-load rejection takes priority over upper speed and uses `$515F`. Upper speed equality locks immediately after the load check.
- **SF-199.** The factory rereads `$0089.5` before the lower-speed selector and before the curve/RPM selector. A native fixture changes the bit between those reads and observes the mixed selection. The default legacy slot uses the rereading implementation. The alternate frozen helper's stable-state suite passes, but its captured-lock implementation remains pending for live context.
- **SF-200.** Slot 1 publishes the retained lock request and no `$306A` word on this path. Later slot D reads the live option and request at `$CDE2–$CDF6`. A native retained sequence publishes `$7F00 → $7FFF → $7F00` on separate slot D passes. With nonelectronic mode set, `$C514` skips its electronic TCC word.
- **SF-201.** Slot C samples `$3FFC` after masking interrupts, performs the option-mask RMW and commits before unmasking. The subsequent 20-register refresh runs on both stopped and running routes.
- **SF-202.** Slot D writes shared outputs before MAT acquisition. The succeeding diagnostic call can consume the newly published MAT fault during that same pass.
- **SF-203.** A pending diagnostic bank is seeded only when empty. While nonempty, its contents intersect with live and enabled bits, so newly appearing faults wait for a later seed. After the qualified history commit, the firmware updates the checksum and evaluates a separate lamp mask.
- **SF-204.** Diagnostic flash starts at code 12, then scans retained fault bits under enable masks. The continuous replay reports 12, 13 and 92 three times each and returns to 12.

## Verification

- The dedicated `$ADAA` suite passed **13,960 C/ROM state comparisons**. The `$C668` suite passed **4,080 C/ROM comparisons**. The slow-fuel suite passed **22,168 comparisons**, including slot 1, retained histories and live input changes. The fuel-air suite completed its separate ADC/MAP BARO prefix coverage.
- The paired slot C/D replay passed **3,495 comparisons**, including **1,360 provider-failure prefixes**. It reached all **64/846** starts and both exits of all **3/208** conditional branches in slots C/D respectively. Those totals include already admitted shared callees.
- Four native cases verify the real slot returns, request countdown and release, fresh lock-bit sampling, and output publisher order and mode exclusion.
- The native handoff verifies the command word at the CPU-visible interface. Electrical coil behavior, wider interrupt histories and independent full equivalence remain open.

**Checkpoint.** Group the remaining resident EGR demand, duty, flow and output paths across the fast scheduler and the relevant slow slots.
