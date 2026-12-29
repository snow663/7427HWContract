# Batch 36 — Slot F diagnostics and fault reactions

Baseline `49194af`. This batch adds 554 instruction starts in 22 modules. It follows the complete Slot F sequence from $7B5A through the previously reviewed suffix, covers all ten diagnostic observations called by $C4F5 and groups $E62D with the $E6BC reaction scanner, its seven wrappers and the adjacent reserved return.

| Factory scope | Reviewed behavior |
|---|---|
| $7B5A–$7B6C and $C4F5–$C513 | Publish transmission outputs, execute all ten diagnostic calls in order, run the two scheduled reactions and slow fuel, then request refresh. The diagnostic callees check freeze independently. |
| $E905–$EA3F | Track the two brake speed episodes with separate age windows, observation flags, timers and recovery budgets. Keep the conditional nonzero age stores and the native byte wrap. |
| $EC2D–$EC78 and $ECFF–$ED3E | Use current error magnitude and the first good-observation recovery. Qualify transmission temperature with separate entry and recovery thresholds and a 16-bit timer. |
| $EE02–$EE5E and $EE61–$EF2A | Preserve signed applied and released slip checks, the top-gear word-magnitude calculation, and the distinct gear/TCC and recovery gates. |
| $EF88–$F130 | Keep all four open ratio windows, the low-gear ceiling and high-gear floor, and the ordered input-fault and recovery logic. |
| $E62D–$E6F4 | Scan the nine live fault banks in descending order. The primary reaction tests alternate bits as set. The common scanner tests them as clear and returns A/N/Z to the wrapper. Each wrapper owns one published bit. |

## Significant findings

- **SF-139.** A new Slot F observation can drive a reaction in the same pass. The fixture qualifies $EC2D to set $001C.1 while retaining an unrelated high bit in both output bytes. Alternate clear yields $0098=$80 and $0099=$90. Alternate set yields $0098=$88 and $0099=$80. Both runs reach slow fuel and the refresh request.
- **SF-140.** Freeze at $003B.2 keeps the observation timer at $0176 unchanged, while an already-live fault still qualifies the later injection reaction. The per-observation branch leaves the scheduled suffix callable.
- **SF-141.** Current-fault recovery can consume the allowance on the first good observation. With counter $FE and limit $FF, the two native increments write $00. A later good observation retains the reasserted live bit because $0095.5 remains set.
- **SF-142.** Transmission-temperature sensor fault $001B.6 blocks entry to the hot fault. The native recovery path ignores that gate. In the directed test, the timer crosses $00FF to the $0100 threshold and a reading below the lower threshold clears the hot fault with the sensor flag set.
- **SF-143.** The common scanner starts at X+9 and stops at the first nonzero masked bank. It restores B and Y, then uses TSTA to publish the result flags. With the bank-9 match admitted, the replay returns A=$02 after one bank. With that alternate bit set it scans all nine and returns A=$00.

## Verification

The Slot F and slow-fuel C/ROM suites passed 43,299 and 22,168 comparisons respectively. Their combined traces reached 509 of the 554 new starts. Six native tests establish the same-slot ordering and live fault propagation, freeze behavior, first-good current recovery, temperature threshold behavior, the scanner return ABI, and every wrapper's set and clear path. These native traces cover the remaining 45 starts, including the common scanner's other callers and the reserved RTS. The combined replay evidence reached 554 of 554 new starts.

Physical sensor and actuator response, independent timing proof and the broader relationship between live, logged and service-cleared faults remain separate investigation points.

**Checkpoint.** Follow the remaining shared fault reactions at $E5CF, $E5F1, $E60B and $E6F5 into their scheduled callers and the adjacent transmission input monitors.
