# Native $0D on the 7427

**With equivalent calibration and state, BDWM `$0D`, BJKZ `$0E` and BMHM `$31` use the same core TBI fuel calculation.** The main differences for a manual-transmission engine are when the MAP sample reaches the filter, how coolant temperature indexes spark correction, and which transmission output calls still execute. BMHM also has a timed transmission torque request that can affect spark.

## What remains different with the same tune

Compare corresponding fields, the same input signals and the same initial state. Keep arithmetic constants, tests, masks, subroutine order and register writes in the comparison. A different table address or value alone does not establish a new algorithm.

### MAP sample order

On an ordinary TOC3 pass, all three run the same MAP filter. **The periodic sample and filter run in opposite order.**

| Step | BDWM `$0D` | BJKZ `$0E` | BMHM `$31` |
| --- | --- | --- | --- |
| First | Read `$082E` at `$7A41` and store the filtered result at `$7A89` | `$7A7A → $7C6D` calls the ADC routine at `$7C97` | `$797A → $7B6D` calls the ADC routine at `$7B97` |
| Second | `$7AB3` calls the ADC routine, which can write `$082E` at `$EEF3` | `$7AF2 → $7CA7` reads `$082E` at `$7CAA` after the possible write at `$F2E8` | `$79F2 → $7BA7` reads `$082E` at `$7BAA` after the possible write at `$F256` |
| Fuel path reads the filtered byte | `$7F23` reads `$01E9` | `$7F40` reads `$01C5` | `$7E40` reads `$01C6` |

Suppose raw MAP was 80 and the periodic conversion returns 120. On a normal pass with valid MAP and `$50` bit 0 clear, BDWM feeds 80 to the filter and saves 120 for the next pass. The other two can feed 120 to the filter immediately. The filter output also depends on the previous filtered value and gain.

When `$50` bit 0 is set, the periodic routine skips that MAP store. The REF interrupt owns it at `$75D8 / $762B / $752B`. This distinction rules out a blanket one-tick delay in BDWM. The [scheduler and overrun paths](code-differences.md#what-happens-on-a-scheduler-tick) also differ. BDWM resets the stack on its normal tick and returns to WAI. The other pair can return from an overrun by RTI and resume an interrupted pass.

### Coolant spark lookup

BDWM `$A812–A81A` passes `min(c, 244)` to the interpolator. BJKZ `$A83C–A84B` and BMHM `$A73C–A74B` pass the raw coolant byte `c` through 176, then use `2 × (min(c, 208) − 88)`.

**Identical-table example.** With coolant byte 184 (about 98 °C), BDWM passes 184 and the other two pass 192. All three lookup headers use an offset of 16 on this axis. The interpolator splits each interval into 16 fractions. BDWM is halfway between zero-based rows 10 and 11. The other two are exactly on row 11. Even if the cells are copied identically, the correction can differ where those rows differ. This is the coolant correction, separate from the main RPM × MAP spark table.

### Manual mode and spark

All three have the same 45-instruction manual spark correction at `$A9D8–AA3D / $AA12–AA77 / $A912–A977`. It tests `$400F` bit 7, initializes an RPM history at idle, then uses the signed RPM difference and a TPS-dependent filter off idle. It can add spark for a negative difference and subtract for a positive one.

**The same manual flag has a different effect on the output routine.** In slots 3, 7, 11 and 15, every BDWM call to `$C32A` requires both high bits of `$400F` clear. Setting the manual bit skips those four calls. BJKZ and BMHM call `$C609 / $C514` directly in the corresponding slots. They update the gear bits in `$4C` before a later bit 6 test for TCC. This finding is limited to those four calls. BDWM still has a separate `$3068` store and 3–2 calculation.

The BDWM listing prints its dispatch table as instructions. The [checker](compare.py) decodes the candidate table bytes back to the printed sequence, then checks the four guards and call sites. This reconstruction is provisional pending the ROM.

The [torque request paths](code-differences.md#torque-reduction-and-spark) are distinct from manual RPM correction. BDWM consumes a term at `$0154` whose producer is unresolved. BJKZ and BMHM additionally gate a subtraction from `$55F2` on `$A4 & $0F`. BMHM adds a timed release state and second torque retard limit. These paths require an active request or state to change spark.

### Service override

BDWM goes directly from the throttle kicker option test to its active-state check. BJKZ and BMHM insert a serial override check at `$9FF3 / $9EF3`. The Mode 4 handler also pairs the state and output shadow differently. With the command bit set, all set `$37` bit 2, but BDWM `$A529 → $9305` sets `$4B` bit 7 while BJKZ `$A553 → $933C` and BMHM `$A453 → $923C` clear it. The opposite command reverses these choices. This describes software shadow writes during service control. It does not establish pin polarity or a difference in ordinary idle targets.

## What matches after address translation

[compare.py](compare.py) checks **1,014 consecutive instruction starts** from VE selection through O2 control. Every mnemonic, normalized operand, mask and translated branch or call target matches. These include the sync/async decision, packet accumulation and minimum test, and the injector command sites. The [off-idle example](engine.md#when-the-same-inputs-select-different-fuel-modes) uses different tuning values. With equal limits, mode flags, BPW, MAP and RPM, the selector makes the same decision.

| Matched operations | BDWM | BJKZ | BMHM | Sites |
| --- | --- | --- | --- | ---: |
| VE, fuel math, limits, delivery and command paths | `$8069–866D` | `$8086–868A` | `$7F86–858A` | 632 |
| Crank fuel calculation | `$866E–86F5` | `$868B–8712` | `$858B–8612` | 67 |
| Battery state, O2 preparation and control | `$86F6–8A00` | `$8713–8A1D` | `$8613–891D` | 315 |

**Crank-to-run and knock.** All three qualify run fuel and spark separately using REF period comparisons and counters. The thresholds and pass counts come from the tune. All three also have the burst knock qualifier and the separate knock acquisition interrupt. An option bit determines whether the burst qualifier runs.

Additional matched sections cover load and run qualification, desired idle RPM, block learn logic, spark corrections, the knock interrupt and arithmetic helpers. The nine checks cover 2,046 BMHM instruction starts in total. They keep immediate arithmetic, indexed offsets and bit masks intact. They translate code targets, specific RAM and calibration references and address loads. Equal call sites do not prove equivalent external code or equal incoming data. This is a bounded static comparison.

**Two different constants can still produce the same result.** The TPS acceleration enrichment saturation loads at BDWM `$803A / $8047` read 65525 where the others load 65535. Both have `$FF` in A. At the first site the next instruction replaces B. At the second, only A is stored at `$8053`, and both following paths replace B before using it. This printed difference leaves the enrichment byte unchanged.

**Unresolved listing differences.** Two BDWM RPM-coordinate constants at `$A6E4 / $A6EE` look inconsistent with the other versions. The values feed `$61`, a spark lookup coordinate. The separate `$62` calculation reloads `$083D` at `$A6F6`. The BDWM retained idle test at `$9426` and BJKZ hot open-loop AFR clamp at `$8A4D` also need ROM confirmation. These sites fall outside the matching runs above. See [listing limitations](engine.md#limits-of-the-printed-evidence).

## Applications and transmission architecture

| What to compare | BDWM `$0D` | BJKZ `$0E` | Factory BMHM `$31` |
| --- | --- | --- | --- |
| Application in this comparison | 5.7 L, M30, 4L60E | 7.4 L, MT1, 4L80E | 7.4 L, 4L80E |
| Reset entry → main code | `$F8D3 → $7200` | `$FCBB → $7200` | `$FC29 → $7100` |
| Transmission speed calculation | Ratio and output speed at `$B07F` | Input pulse capture at `$B069` | Input pulse capture at `$AF74` |
| 3–2 shift solenoid | Duty calculation at `$CD23`, write to `$306C` at `$C3B6` | Gear output routine returns after `$306A` | Same as BJKZ |
| Learned pressure cells + check byte | 3 × 4 + 1, reset to `$00` | 3 × 17 + 1, reset to `$80` | 3 × 17 + 1, reset to `$80` |
| Transmission retard input to spark | `$0154` read, producer unresolved | `$015A` and one torque limit | `$015A` plus timed request and second limit |
| Engine / transmission Mode 1 message 0 payloads | 63 / 66 bytes | 63 / 65 bytes | 63 / 65 bytes |

**Address reuse can be misleading.** At `$492A` BDWM holds minimum asynchronous BPW, BJKZ holds the sync-to-async threshold and BMHM holds the async-to-sync threshold. In RAM, `$015A` is an error 15 timer in BDWM and a spark retard request in the other two. Use the instruction that consumes a value to identify it before moving a definition or routine.

## Where to look

| Reference | Contents |
| --- | --- |
| [Original $0D_HACK.SRC](source/%240D_HACK.SRC) | Unmodified BDWM listing, with the supplied comments and line endings. |
| [Hardware, scheduling and transmission](code-differences.md) | Reset and I/O, scheduler, speed calculation, shift solenoids, 3–2 PWM, adaptive memory, torque management and evidence limits. |
| [Engine and scanner comparison](engine.md) | Crank-to-run, fuel calculation, the mode example, spark, knock, IAC and useful ALDL offsets. |
| [Interrupt vectors](vectors.csv) · [Hardware operands](hardware.csv) | All 32 vector words and 57 distinct explicit `$3xxx` operand addresses with the referring instructions. |
| [Comparison checks](compare.py) | Compares 54 selected fields and tables, both Mode 1 message 0 payloads, and instructions in fourteen bounded program ranges. |
| [BJKZ vs BMHM](../0E/code-differences.md) | The separate two-way trace of the additional BMHM torque state and the adaptive checksum changes. |

## Identity and verification

The [listing header](source/%240D_HACK.SRC#L1-L25) names BDWM/9042, P/N 16189041, MY94, GT4 (3.73), PCM 16196395 superseded by 16197427. The transmission stream and the 3–2 calibration explicitly name 4L60E. The [Moates application guide](https://shop.moates.net/pages/92-95-tbi-trucks-with-4l60e-and-4l80e-transmissions-16197427-16196395-16156930-16168625) also associates these masks with this PCM family.

The listing declares `$0D` at `$4008` and tests it at `$72E1`. Its word at `$4000` is `$23AF` (9135), which disagrees with 9042 in the header. The checksum field at `$4006` reads `$0000`. The file contains mixed application comments and conflicting labels. Retain these discrepancies when identifying a matching ROM.

| Evidence | Basis |
| --- | --- |
| BDWM | Supplied listing, 1,612,397 bytes, SHA-256 `5f55f0be6b08e42a7c0a62df17097b872a691bcd12349285f21a0d099a2c344b` |
| BJKZ | [Supplied listing](../0E/source/BJKZ_HAC.src) and [definitions](../0E/definitions/) with hashes in the [earlier comparison](../0E/compare.py) |
| BMHM | [Factory byte ranges](../maps/structure/bmhm_ownership_rom_evidence.json) checked against SHA-256 `6188975246cf0042979f3a1694e3d43a2985a1452e7547a3b9e8a66d10e65004` and the [instruction inventory](../maps/structure/factory_global_instructions.csv) |

Run `python3 -B 0D/compare.py --check` from the repository root with Python 3.10 or later. Omit `--check` to regenerate the two CSVs for vectors and hardware. The remaining four comparisons run in memory and are checked against saved digests. [The script](compare.py) uses the repository's [HC11 decoder](../tools/factory_rom_decode.py) and the [existing BJKZ comparison](../0E/compare.py) from [95e7916](https://github.com/snow663/7427HWContract/tree/95e7916ff0c3240540c35ebb23bb722ec5c7a3cc). It verifies the input identities, all 14,523 BMHM instruction records, selected paths and the example's branch conditions.

**Evidence limit.** BDWM and BJKZ are disassembly listings. Only BMHM was verified against a complete ROM image. These are static comparisons. There is no new BIN, flash procedure or claim of a road test.
