# Native $0D on the 7427

**BDWM handles the 4L60E with different speed inputs, shift commands and learned pressure corrections.** BJKZ `$0E` and BMHM `$31` are much closer to each other. All three initialize the same HC11 register page at `$3000` and use the same injector command addresses. The difference a manual-transmission truck can still see is in the engine controls, especially cranking, fuel delivery mode, coolant spark correction and knock qualification.

| What to compare | BDWM `$0D` | BJKZ `$0E` | Factory BMHM `$31` |
| --- | --- | --- | --- |
| Application in this comparison | 5.7 L, M30, 4L60E | 7.4 L, MT1, 4L80E | 7.4 L, 4L80E |
| Reset entry → main code | `$F8D3 → $7200` | `$FCBB → $7200` | `$FC29 → $7100` |
| Transmission speed calculation | Ratio and output speed at `$B07F` | Input pulse capture at `$B069` | Input pulse capture at `$AF74` |
| Shift command bits in `$004C`, indexed 0–3 | `03 02 00 01` | `01 00 02 03` | `01 00 02 03` |
| 3–2 shift solenoid | Duty calculation at `$CD23`, write to `$306C` at `$C3B6` | Gear output routine returns after `$306A` | Same as BJKZ |
| Learned pressure cells + check byte | 3 × 4 + 1, reset to `$00` | 3 × 17 + 1, reset to `$80` | 3 × 17 + 1, reset to `$80` |
| Transmission retard input to spark | `$0154` read, producer unresolved | `$015A` and one torque limit | `$015A` plus timed request and second limit |
| Fuel run / spark run thresholds, approximate RPM | 275 / 400 | 306 / 450 | 300 / 450 |
| Spark run qualification count | 6 | 2 | 2 |
| TBI synchronous at idle | Selected | Selected | Selected |
| Engine / transmission Mode 1 message 0 payloads | 63 / 66 bytes | 63 / 65 bytes | 63 / 65 bytes |

The transmission layout and spark lookup code differ between these programs. The engine displacement, injector sizing, thresholds and table values describe **these particular tunes**. For example, the 5.7 L data in BDWM cannot establish how a different engine calibrated under `$0D` would run.

## Why it matters for engine work

**Off idle, the same code can choose another delivery mode.** With the TBI selector entered in sync, MAP byte 120, RPM byte 60 (1,500 RPM) and synchronous BPW count 100, BDWM selects the asynchronous calculation. BJKZ and BMHM stay synchronous. This comes from the MAP and RPM limits in the [shared selector](engine.md#when-the-same-inputs-select-different-fuel-modes). The idle gate overrides that example in all three.

**Spark has a real code difference.** A raw coolant byte of 184 reaches the coolant spark lookup as 184 in BDWM and 192 in the other two. Copying a spark table alone leaves this difference in place. The main spark bias differs too.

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
