# Native $0E on the 7427

**BJKZ and factory BMHM use the same HC11 register base and the same board addresses at the sites checked.** BMHM adds a timed transmission torque request and a second spark retard limit. The two versions also update the checksum for learned shift values in opposite directions. For engine work, both main spark tables and all 176 open-throttle VE cells match. Several inputs to the fuel calculation still differ.

This comparison uses the supplied BJKZ `$0E` disassembly and the repository's factory BMHM `$31` bytes. Treat BJKZ instructions and values as **listing evidence** until a matching BJKZ ROM is available. The comparison covers these two releases. Other calibrations using the same masks can differ.

## Files and evidence

| File | What it contains |
| --- | --- |
| [BJKZ_HAC.src](source/BJKZ_HAC.src) | Original HAC listing. The header names MY94 L19, MT1, linear EGR, PCM 16196395, A219 engine and A220 transmission. |
| [0E_TPV5_v250.xdf](definitions/0E_TPV5_v250.xdf) | 93V8S10's Advanced `$0E` definition, 64 KiB image with zero base offset. |
| [A219 $0E TP5 v250.adx](definitions/A219%20%240E%20TP5%20v250.adx) | 93V8S10's engine scanner definition for 8192 baud, Mode 1, message 0. No A220 definition was supplied. |
| [Code differences](code-differences.md) | Reset, hardware, exact PC translations, extra instructions, branch conditions, adaptive arithmetic and uncertain source rows. |
| [XDF crosswalk](xdf-crosswalk.csv) | One row per address-bearing definition ID, including counts of raw cells compared and different. |
| [A219 byte map](a219-message-0.csv) | All 63 payload offsets with both descriptor locations, source words and ADX names. |
| [Moved references](moved-references.csv) | Observed RAM and calibration operand pairs and all their paired instruction PCs. |
| [Hardware sites](hardware-sites.csv) · [Code coverage](code-coverage.csv) · [Exceptions](code-exceptions.csv) | Site-by-site I/O comparison, counts by BMHM function group and every instruction outside the ordinary matches. |

Both supplied definitions explicitly list **16197427** among the supported PCMs. The 16196395 in the listing describes the source application. This folder preserves the three supplied files byte for byte and keeps the native comparison separate from the [7060 D8 port](../../7060-7427-hybrid/README.md). No code, calibration, scanner definition or firmware image has been patched.

## What changes on the engine side

| Item | BJKZ `$0E` | BMHM `$31` | Evidence |
| --- | --- | --- | --- |
| Air/fuel mode and digital I/O bytes | `$400B–400F` | `$400B–400F` | Both read `04 B7 82 03 10`. Synchronous fuel at idle, `$400B` bit 2, is set in both. |
| Crank-to-run fuel threshold | `$4135` = 3208 | `$4135` = 3276 | About 306.4 vs 300.1 RPM using the V8 XDF conversion. Both use a count of 2 at `$4143`. |
| Normal, cut-off and torque retard limits | `$4146/48/4A` = `$FFFE` each | Same starts, `$FFF5` each | BMHM also reads a separate word at `$414C`, detailed below. |
| Open and closed throttle main spark | `$4167 / $428B` | `$4169 / $428D` | All 289 cells in each table match. |
| Knock attack, recovery, minimum counts, bias, delay | `$4592 / $45A3 / $45D9 / $461A / $465B` | `$4594 / $45A5 / $45DB / $461C / $465D` | All 17, 17, 65, 65 and 65 cells match respectively. |
| Open-loop enrichment lower temperature | `$48E2` = 29 | `$48E4` = 0 | About −18.25 vs −40 °C. The compare at `$8B32 / $8A32` skips the window at or below this value. |
| Async-to-sync and sync-to-async BPW | `$4928 / $492A` | `$492A / $492C` | Raw thresholds 33 and 20 in both. MAP and RPM thresholds are also equal. |
| Async maximum and minimum, sync minimum and replacement | `$4930 / $4932 / $496B / $496D` | `$4932 / $4934 / $496D / $496F` | Raw 786, 92, 32 and 32 in both. |
| Open-throttle and idle VE | `$49D6 / $4A89` | `$49D8 / $4A8B` | All 176 open cells and 87 comparable idle cells agree. One conflicting listing label is excluded. |
| Temperature input to air-density calculation | `$4AF2` | `$4AF4` | 5 of 17 cells differ. See the fuel path below. |
| TBI injector flow word | `$4D90` | `$4D92` | Same raw 7008, about 8.55 g/s by the TBI definition. Other injector types share this address with different conversions. |
| Idle targets by temperature, P/N and Drive, A/C off and on | `$4F30 / $4F3F / $4F4E / $4F5D` | `$4F32 / $4F41 / $4F50 / $4F5F` | All four 15-cell tables match. |
| Fuel cut and resume speeds | `$4969 / $496A` = 85 / 83 | `$496B / $496C` = 98 / 96 | MPH per the definitions. These are calibration values. |

**Why equal VE can still give different fuel.** BJKZ `$E37F–E38A` and BMHM `$E2ED–E2F8` look up the temperature term, multiply the result by 128 and add 29,824. They store it at `$0235 / $0236`. The fuel calculation loads that word into X for `FDIV` at `$80DB–80DE / $7FDB–7FDE`. In zero-based cells 6–10 the raw table values are `72, 84, 96, 108, 120` versus `66, 78, 90, 104, 116`. That changes the divisor even with identical VE and injector flow. It does not predict final pulse width without the other inputs.

**Where the transmission calibration differs most.** The rising and falling pressure tables remain at `$6E5C` and `$6F80`. They differ in **176/289** and **245/289** cells. The load-based offset at `$6643` differs in 39/51 cells. Both added-pressure tables at `$61B6 / $62DA` match in all 289 cells each. The forced 1–2 threshold at `$5D3C` is 37.5 vs 45 MPH by the XDF. The code 39 enable bit at `$5B03` is clear in BJKZ and set in BMHM. These are differences between the two tunes. The [torque-management and adaptive changes](code-differences.md) involve different instructions.

## How to translate an address

**Start with the kind of address.** The same offset does not work for a CPU port, a RAM variable, a table and a routine.

| Address kind | BJKZ → BMHM |
| --- | --- |
| HC11 and board I/O | Same operands at the reviewed sites, including `$103D` during reset, the `$3000` register page and `$3Fxx` board accesses. |
| RAM | 282 distinct operand pairs shift by one byte among the observed references from `$015E` through `$032A`. Check [the actual uses](moved-references.csv). Direct-page flags, scan buffers and many other locations stay fixed. |
| XDF entries through `$414A` | 120 shared entries at the same start addresses. |
| XDF entries starting at `$414C` through `$5214` | All 611 shared entries start two bytes later in BMHM. |
| XDF entries starting at `$5B00` through `$6F80` | All 154 shared entries have the same starts. |
| Program counter | Use the [six address intervals](code-differences.md#program-addresses). The offset changes five times. |

**The collision at `$414C` matters.** BJKZ reads a one-byte crank-to-run spark multiplier here. BMHM reads a two-byte torque retard limit and moves the multiplier to `$414E`. This explains the two-byte shift in the shared engine fields. Another collision is `$492A`, which selects opposite directions of the sync/async transition.

Table instructions can point at a header. For example, BJKZ `$80AA` loads `$49D3` and BMHM `$7FAA` loads `$49D5`. The open-throttle VE cells start three bytes later in each image. The XDF crosswalk gives the cell addresses.

### Scanner compatibility

The A219 ADX requests `F4 57 01 00 B4`. Its reply layout is 67 bytes with 63 payload bytes starting at offset 3. The engine Mode 1/0 descriptor is at `$51ED / $51EF`. Both nine-byte headers contain the length field `$40` and buffer `$036C`. The 63 pointer words start at `$51F6 / $51F8`. **40 words match and 23 increase by one**, with the same payload slots. The separate `$F5` transmission Mode 1/0 descriptor starts at `$53D6 / $53D8`.

| A219 item | ADX offset, zero-based | BJKZ source word | BMHM source word |
| --- | --- | --- | --- |
| Battery voltage | `0x0F` | `$00A7` at `$5214` | `$00A7` at `$5216` |
| O2 | `0x12` | `$01D4` | `$01D5` |
| Spark advance | `0x2C` | `$31EF` | `$31F0` |
| Knock retard | `0x37` | `$020B` | `$020C` |
| Base pulse width | `0x38` | `$324B` | `$324C` |
| Raw EGR pintle or wideband alias | `0x3C` | `$01B3` | `$01B4` |

The serial code treats `$1000–3FFF` source words specially. At `$F94A–F96E / $F8B8–F8DC` it conditionally masks the high byte with `$CF` when `$0050` bit 3 is clear, reads a word and stages its low byte at `$0366`. For instance, `$324B` then reads from `$024B`. A scan pointer in the `$3xxx` range alone is poor evidence of a hardware port.

The ADX offers **Desired AFR** as an alternate interpretation of the battery byte. Both stock references still select `$00A7`. The wideband definition also reuses an EGR channel. The ADX names describe scanner options and do not establish a firmware modification or the sensor connected to a truck.

## Reproduce the comparison

From the repository root, run `python3 0E/compare.py --check` with Python 3.10 or later. Omit `--check` to regenerate the six CSV files. [compare.py](compare.py) records input hashes, runs the [repository HC11 decoder](../tools/factory_rom_decode.py) and verifies each factory instruction against the [BMHM evidence](../maps/structure/bmhm_ownership_rom_evidence.json). The base snapshot is [acdfd7d](https://github.com/snow663/7427HWContract/tree/acdfd7d6a4ee6df768ad014cb2d008e83351e8bd).

The comparison joins the two XDFs by unique ID and checks type, element width, row and column counts, mask, type flags and value equation. The [reference XDF](../definitions/source/Advanced_31_TP5_v251.xdf.gz) filename says v251 and its internal version says v250. Its two extra `$FE9F` switches for open-loop idle and global closed-loop disable are definition additions. They are excluded from the stock code findings.

Of **885 paired definitions**, 839 have identical complete raw data, 22 have complete data with a difference, and 24 have incomplete evidence. Several definitions can share one address. These totals include ID fields and aliases. The comparison uses numeric FCB/FDB declarations and three contiguous tables with verified start, size and end anchors. A missing or conflicting byte stays unknown. For example, the idle VE block gives `$4AAE` as 175 and a later IAC line repeats that address as 145. The script leaves that cell unresolved. A zero difference count with partial coverage applies only to cells actually compared.
