# BJKZ `$0E` and BMHM `$31` code differences

[Native $0E index and calibration comparison](README.md) · [Instruction exceptions](code-exceptions.csv) · [Hardware sites](hardware-sites.csv)

The clearest change is a new transmission torque-management state in BMHM. It has an entry gate, a countdown, a scaled request and a distinct spark limit. Another change reverses the checksum adjustment when the controller replaces learned shift values. The board interfaces show much less variation.

Addresses below are CPU addresses, with BJKZ first. The BJKZ side comes from [the supplied HAC listing](source/BJKZ_HAC.src). The BMHM side comes from [the rooted instruction inventory](../maps/structure/factory_global_instructions.csv), checked against [factory image bytes](../maps/structure/bmhm_ownership_rom_evidence.json). The [BMHM HAC listing](../source/31/BMHM_HAC_ORG_7100_to_end.asm) is useful for reading comments. In a conflict, use the BMHM bytes.

## Program addresses

BJKZ declares zero bytes at `$7100–71FF` and starts its main code at `$7200`. BMHM starts at `$7100`. Five additional sections in the BMHM alignment total 110 bytes, so the distance between the two programs shrinks from `$100` to `$92`.

| BJKZ interval | BMHM interval | Subtract from BJKZ PC | BMHM code immediately following this interval |
| --- | --- | --- | --- |
| `$7200–ABE3` | `$7100–AAE3` | `$100` | `$AAE4–AAEE`, 11 bytes to select a retard limit |
| `$ABE4–DAC4` | `$AAEF–D9CF` | `$0F5` | `$D9D0–D9EE`, 31 bytes to qualify a request |
| `$DAC5–DAF7` | `$D9EF–DA21` | `$0D6` | `$DA22–DA2E`, 13 bytes to set a flag and load a timer |
| `$DAF8–DB47` | `$DA2F–DA7E` | `$0C9` | `$DA7F–DA82`, 4 bytes to branch on the flag |
| `$DB48–DB6C` | `$DA83–DAA7` | `$0C5` | `$DAA8–DADA`, 51 bytes to scale and release the request |
| `$DB6D–FCD6` | `$DADB–FC44` | `$092` | End of the last RTI in this comparison |

Use these intervals to find a candidate counterpart, then check the instruction. They contain embedded data and occasional incorrect disassembly boundaries. They do not translate RAM, calibration fields or the addresses of vector slots. The two 256-byte temperature tables at `$FCD7 / $FC45` and `$FDD7 / $FD45` match byte for byte as declared. The 17 bytes at `$FED7 / $FE45` and 74 bytes at `$FEE8 / $FE56` also match.

## Reset, timing and hardware

All 32 vector words at `$FFC0–FFFF` resolve to corresponding targets under the PC translation. These are the most useful entry points.

| Function | Vector slot | BJKZ | BMHM |
| --- | --- | --- | --- |
| Power reset | `$FFFE` | `$FCBB → $7200` | `$FC29 → $7100` |
| Reference IRQ | `$FFF2` | `$75EA` | `$74EA` |
| TOC5 | `$FFE0` | `$7975` | `$7875` |
| TOC4 | `$FFE2` | `$79D9` | `$78D9` |
| TOC3 periodic work | `$FFE4` | `$7A3D` | `$793D` |
| TOC1 knock | `$FFE8` | `$CF71` | `$CE7C` |
| SCI | `$FFD6` | `$F87C` | `$F7EA` |

Both reset paths set bit 7 at `$0000`, jump to the main entry, set SP to `$03FF`, load X with `$1000`, write **`$03` to `$103D`** and reload X with `$3000`. The value is explicit at `$7206–720A / $7106–710A`. The `$30` text in the [older BMHM metadata](../source/31/metadata.md) conflicts with the factory operand.

| Check | BJKZ | BMHM | Common action |
| --- | --- | --- | --- |
| Chip-select and register setup | `$CD71` | `$CC7C` | Writes `$AC / $CB / $00` to `$305D / $305F / $305E` in that order, then `$90 / $FF / $00` to `$3061 / $3063 / $3065`. |
| Initial board word | `$722B–723A` | `$712B–713A` | `$400B` bit 0 clear selects `$B93A`, set selects `$B91A`. Both write to `$3FFC`. |
| Pump control examples | `$7618 / $A6AA` | `$7518 / $A5AA` | Writes to `$306F`. |
| Run-fuel reference period | `$A681` | `$A581` | Reads `$3FC0`, compares with `$4135` and qualifies with `$4143` before setting `$004F` bit 4. Counter moves from `$0210` to `$0211`. |
| Injector command stores | `$8526 / $8612 / $8671` | `$8426 / $8512 / $8571` | First two store D to `$3FCE`, third to `$3FF2`. |
| Board read and update | `$F481 / $F48F` | `$F3EF / $F3FD` | Reads and writes `$3FFC`. The next section reads `$3060` at `$F492 / $F400`. |

The [hardware report](hardware-sites.csv) starts from the BMHM entries in the [select-access map](../../7060-7427-hybrid/maps/structure/7060_7427_select_accesses.csv). Its 289 rows cover one reset access, 171 CPU page accesses, 40 CSIO1 and 77 CSIO2 accesses. **271** have matching mnemonics and numeric operands. **16** differ only in the translated branch target. The remaining **two** are the read and write below. Indexed effective addresses and resource names come from BMHM. The comparison checks the BJKZ instruction text, without independently proving every caller's X/Y value or a physical connector pin.

### Why the two `$3066` sites look missing

BJKZ calls `$F476` at `$7B32` and `$FB26`. HAC decodes `$F475` as `ADDA #$B6` and continues one byte out of step. Re-encoding the printed instructions at `$F475–F47D` gives `8B B6 30 66 88 80 B7 30 66 39`. Starting at the called address drops the leading `8B` and gives `LDAA $3066`, `EORA #$80`, `STAA $3066`, `RTS`. This sequence matches the BMHM bytes at `$F3E4–F3EC`. The CSV retains both as missing listing rows so this inference stays separate from the literal comparison.

A similar boundary occurs at `$B422`. The instructions printed from `$B420` imply `13 11 BD B4 29 BD B4 5C 39`. Entering two bytes later gives calls to `$B429` and `$B45C` followed by RTS. BMHM `$B32D` calls `$B334` and `$B367` in the same order. These interpretations can be confirmed against a BJKZ image.

## Transmission torque request and spark retard

The call order shows how the new state reaches the spark calculation. Follow the state builder, amount selector, alternate path and limiter in that order.

| Stage | BJKZ | BMHM | What changes |
| --- | --- | --- | --- |
| Call sequence | `$C5DD / $C5E0 / $C5E3 / $C5E6` | `$C4E8 / $C4EB / $C4EE / $C4F1` | Both call four stages. Entry addresses and internal tests differ. |
| State builder | `$DAAC` | `$D9B7` | On the selected range change, both set `$A4` bit 0 and clear `$015D`. BJKZ clears mask `$02`. BMHM clears `$12` and adds the qualification below. |
| Exit from the timed phase | `$DAEE–DAFB` | `$DA18–DA32` | BJKZ clears bits 0–1. BMHM first checks bit 1, sets bit 4 when it was active and copies `$70D2` to `$015E`. It then clears bits 0–1. |
| Amount selector | `$DB38` | `$DA6F` | The BMHM dispatcher tests bit 4 after bit 1 and before bit 2. It branches to `$DAA8` for the extra step. |
| Alternate path and limiter | `$DB74 / $C53C` | `$DAE2 / $C447` | The mask on `$A4` expands from `$07` to `$17` so the new bit participates in both gates. |
| Spark calculation | `$A916 / $ABDC` | `$A816 / $AADC` | Both subtract the request at `$015A`. The later limit selection is different. |

**Entry qualification.** At `$D9D0` BMHM takes the reverse case directly to the gear check. Otherwise `$70D4` bit 0 must be set. Gear byte `$D9` equal to 2 or 3, or a speed byte `$D7` above `$70D3`, clears the newly requested bit 0. The corresponding BJKZ path proceeds directly from clearing `$015D` to the `$A4 & $03` test.

**Countdown.** The additional `$DAA8–DADA` path uses `FDIV` on the remaining and initial counts, multiplies by `$55F3`, stores the high result at `$015A` and decrements `$015E`. If bit 2 is set and the amount is at or below `$55F4`, it stores that floor and clears bit 4. Otherwise it clears bit 4 when the counter expires. The BMHM bytes at `$70D2–70D4` are `14 64 01` hex, and `$55F3/$55F4` contain `39 00` hex. BJKZ lists zeros at those five addresses. This is a count of service passes. The code alone here does not establish elapsed time on a vehicle.

**Spark limit.** With `$015A` nonzero, BJKZ `$ABE1` loads `$414A` and compares it directly with current retard at `$01ED`. BMHM `$AAE1` also loads `$414A`, then uses these tests before the signed comparison against `$01EE`.

| Condition in BMHM | Selected path |
| --- | --- |
| `$A4 & $08` set | Keep `$414A` and branch to `$AAEF`. |
| Bit 3 clear and any bit in `$17` set | Load `$414C` at `$AAEC`. This word is `$0000` in the factory image. |
| Neither test active, or `$015A` zero at entry | Go to `$AAF7` for the fuel-cut or ordinary limit at `$4148` or `$4146`. |

The combined test at `$A908 / $A808` still uses mask `$0F` in both versions. A blanket replacement of every test on `$A4` would change behavior. Likewise, BJKZ `$A623` reads **one byte** at `$414C` for the startup multiplier. BMHM `$A523` reads that byte at `$414E`. This is the first shared engine-field shift in the XDF comparison.

## Learned shift values and checksum

At startup both versions sum 52 bytes in descending order. The range is `$02F7–032A` in BJKZ and `$02F8–032B` in BMHM. A nonzero final sum or an all-zero block causes a refill with `$80` at `$7360 / $7260`. The last byte is the running check byte for three groups of 17 learned cells.

For one replacement, let `S` be the old check byte, `old` the cell and `new` its replacement. All arithmetic below wraps at eight bits.

| Operation | BJKZ | BMHM |
| --- | --- | --- |
| Scheduler calls | `$7BCE → $BAE3`, `$7BD1 → $BA94` | `$7ACE → $B9EE`, `$7AD1 → $B99F` |
| Restore from a table | `$BAC5–BAD1` gives `S − old + new` | `$B9D0–B9DC` gives `S + old − new` |
| Return to neutral | `$BB0D–BB17` gives `S − old + 128` | `$BA18–BA22` gives `S + old − 128` |
| Learned-value write | `$BD14–BD22` | `$BC1F–BC2D` |

The BMHM replacement arithmetic preserves the sum of the cell plus check byte, as does the ordinary learned-value write in both listings. The BJKZ bulk paths as printed change that sum by twice the replacement delta. For an old cell of 130, a new cell of 128 and `S = 126`, BMHM produces 128 and the two bytes still sum to zero modulo 256. BJKZ as printed produces 124 and the sum becomes 252. This is a specific ROM verification target. It does not establish that a truck lost learned values.

The adaptive limit lookup also differs. Both first load the pointer at `12,Y`. The next load is `0,Y` at BJKZ `$BCFC` and `6,Y` at BMHM `$BC07`. Verify the earlier instruction and the pointer table together before attributing a shift-quality symptom to it.

## Other differences and source quality

| Location, BJKZ / BMHM | Finding and confidence |
| --- | --- |
| `$72E1 / $71E1` | Production mask check is `CMPA #$0E` vs `CMPA #$31`, matching the respective `$4008` IDs. |
| `$7316 / $7216` and `$7328 / $7228` | On a retained-check failure the listing gives first clear lengths `$0012 / $000B` and later lengths 115 / 177 decimal at bases `$029C / $029D`. The first ranges overlap the next clear. The latter cover through `$030E / $034D` if taken literally. The BJKZ first count conflicts with its comment. |
| `$8A49–8A4F / $8949–894F` | Both compare coolant with 192 before the AFR lookup. Above that threshold the BJKZ line loads 190 and BMHM loads 192. Check the BJKZ immediate against the ROM. |
| `$EE88 / $EDF6` | With X at `$5B00` the BJKZ text uses `$06,X` and BMHM uses `$A6,X`. That selects a fault mask versus the listed code 83 threshold. BJKZ itself labels `$5BA6` as the threshold. A missing hex digit is plausible. |
| `$72B0`, `$9647–964B` | Ambiguous immediate punctuation and malformed IAC branch operands, including `Ls`. BMHM tests `$A2` at `$9547 / $954B`. |
| `$E7F1–E812` | The BJKZ call exists but its target falls in a gap in the listing. BMHM provides diagnostic instructions at `$E75F–E780`. A gap cannot establish deletion. |

The BJKZ header says 8050 while `L4000` declares decimal 8075. The listing also repeats `LFF94` with different values and uses byte directives for apparent words at `$FFA0–FFA6`. Keep the original intact. A matching stock ROM would settle these cases, allow a checksum comparison and permit instruction-level verification in both directions.

## Scope of the instruction count

[compare.py](compare.py) walks **14,523 BMHM instruction starts**. It normalizes numeric syntax and compares mnemonic, addressing punctuation, register, operand, masks and targets. **7,784** match numerically. Another **6,638** match the specified translations, comprising 4,475 control targets, 74 high-ROM references, 1,338 RAM shifts and 751 calibration shifts. The five BMHM-only sections above contain **42 instructions**. The other **59 rows** include additional behavior changes, missing addresses, malformed operands and data decoded as instructions. Each is retained in [code-exceptions.csv](code-exceptions.csv). See [code-coverage.csv](code-coverage.csv) for the breakdown by BMHM span.

This is a one-direction comparison against the repository's rooted factory inventory. It cannot detect every BJKZ-only entry, establish cycle equivalence or show that a candidate path executed. The hardware review covers CPU and CSIO accesses. It excludes general memory, indirect accesses with unresolved targets and physical validation.
