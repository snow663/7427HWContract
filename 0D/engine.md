# Engine operation and ALDL

[Overview](README.md) · [Transmission and scheduler](code-differences.md) · [Comparison checks](compare.py)

For an engine-only comparison, start by separating **different instructions** from **the same instructions taking different branches**. The coolant spark index and the throttle kicker gate are examples of changed instructions. The normal TBI sync/async selection and the two run thresholds use shared instructions with different inputs. Changing the transmission alone cannot explain those differences.

## Configuration and cranking

| Address | BDWM | BJKZ and BMHM | Relevant option differences |
| --- | --- | --- | --- |
| `$400B` | `0C` | `04` | BDWM sets the acceleration enrichment limit option. All three select TBI with synchronous idle. |
| `$400C` | `93` | `B7` | Bits 2 and 5 select the crank fuel path and the integrator reset on acceleration enrichment. Both are clear in BDWM. |
| `$400D` | `A4` | `82` | BDWM selects backpressure EGR and the alternate EGR table option. The other pair selects linear EGR. |
| `$400E` | `00` | `03` | The other pair selects MAP/barometric pressure ratio for fuel cut and block learn cell boundaries. |
| `$400F` | `18` | `10` | BDWM sets the burst knock option. The manual transmission bit `$80` is clear in all three examples. |

Option names follow the [BDWM header](source/%240D_HACK.SRC#L29-L88) and [BJKZ / BMHM field definitions](../0E/xdf-crosswalk.csv). The selected states describe the supplied releases.

**Two paths use the crank fuel option.** After the coolant-dependent REF count gate, BDWM `$760F` branches through `$7626` to `$76DD`, skipping the crank pulse work at `$7613`. At `$7F6C` the clear bit allows a coolant and REF count check and can send the adjusted word to `$85D8`. With the bit set, BJKZ `$7662` and BMHM `$7562` fall through to the pulse work in the IRQ. Their `$7F89 / $7E89` branches bypass the other check. This is the option labeled “crank fuel all injectors each DRP.” Other admission gates still apply.

**Fuel and spark qualify separately.** Both compare the period at `$3FC0` against a word. A shorter period means a higher RPM. The qualification counter must also reach its own limit. Approximate V8 RPM below uses `983040 / period`. These are counter passes, with no assumption about the number of milliseconds or reference pulses per pass.

| Decision | BDWM `$0D` | BJKZ `$0E` | BMHM `$31` |
| --- | --- | --- | --- |
| Fuel run, `$4F` bit 4 | `$A657`, `$4136` = 3574, ≈275 RPM | `$A681`, `$4135` = 3208, ≈306 RPM | `$A581`, `$4135` = 3276, ≈300 RPM |
| Fuel counter and required count | `$0234`, `$4144` = 2 | `$0210`, `$4143` = 2 | `$0211`, `$4143` = 2 |
| Bypass to run, `$4F` bit 7 | `$A627`, `$4134` = 2458, ≈400 RPM | `$A651`, `$4133` = 2184, ≈450 RPM | `$A551`, `$4133` = 2184, ≈450 RPM |
| Spark counter and required count | `$0233`, `$4143` = 6 | `$020F`, `$4142` = 2 | `$0210`, `$4142` = 2 |
| Startup spark multiplier, raw | `$A5F9` reads `$414D` = 15 | `$A623` reads `$414C` = 160 | `$A523` reads `$414E` = 160 |

For a rising speed trace BDWM has the lower spark speed threshold but requires more qualifying passes. Which one sets the flag first depends on the trace. The fuel pump timer comparison also uses a different raw limit, 800 at `$4958` versus 240 at `$4960 / $4962`. The separate clear of the run flags is visible at BDWM `$A695–A69F`. The pump limit alone does not define the stall decision.

## When the same inputs select different fuel modes

All three have the same TBI selection sequence at `$84DE–8509 / $84FB–8526 / $83FB–8426`. The control bit for the selected mode is `$3E & $10`. These are the raw values the selector sees.

| Input | BDWM | BJKZ | BMHM |
| --- | --- | --- | --- |
| Base address | `$4920` | `$4928` | `$492A` |
| Starting async, BPW / MAP / RPM thresholds | 46 / 96 / 48 | 33 / 255 / 255 | 33 / 255 / 255 |
| Starting sync, BPW / MAP / RPM thresholds | 33 / 112 / 52 | 20 / 254 / 254 | 20 / 254 / 254 |
| BPW word used for comparison | `$0271` | `$024D` | `$024E` |
| MAP byte | `$01E3` | `$01BF` | `$01C0` |
| RPM byte, RPM divided by 25 | `$62` | `$62` | `$62` |
| Async packet minimum / maximum | 33 / 786 | 92 / 786 | 92 / 786 |
| Sync minimum / replacement | 26 / 26 | 32 / 32 | 32 / 32 |

Once execution reaches this selector, the decision proceeds in three steps.

1. If `$400B` bit 2 and `$50` bit 7 are both set, clear async and take the sync path.
2. Otherwise use the base for an already-async command, or base + 2 for a currently synchronous command. Read the BPW word at this pointer and the MAP and RPM bytes four and five bytes beyond it.
3. Keep the async flag if **BPW ≤ its threshold**, or if **both MAP and RPM exceed their thresholds**. Otherwise clear it at `$854C / $8569 / $8469`. The code compares threshold against input, so the operand order matters on equality.

**Worked example.** Start in sync, off idle, with BPW count 100, MAP byte 120 and RPM byte 60 (1,500 RPM). BDWM sees 100 > 33, 120 > 112 and 60 > 52. It takes the async calculation and first clears `$3FCE`. BJKZ and BMHM see 100 > 20 but 120 ≤ 254, so they clear the flag and stay in sync. With BDWM at MAP exactly 112 or RPM byte exactly 52, this example stays synchronous. The [comparison script](compare.py) checks the actual selector instructions, equality cases, idle override and example against each input.

**Packet admission is another decision.** At `$8559 / $8576 / $8476` an accumulated amount is compared with the maximum and minimum. For a sum of 60, below the shared maximum, BDWM passes its minimum of 33. The other two branch on 60 ≤ 92. Even with the idle override, `$8555 / $8572 / $8472` can still check `$3D` bit 7 for pending async work. The selector alone cannot establish whether an individual pulse occurred. Commands reaching the injector ASIC and the physical pulse train are separate observations.

## Base pulse width and calibration

| Operation | BDWM | BJKZ | BMHM |
| --- | --- | --- | --- |
| Open VE header → first cell | `$49CB → $49CE` | `$49D3 → $49D6` | `$49D5 → $49D8` |
| Idle VE header → first cell | `$4A7E → $4A81` | `$4A86 → $4A89` | `$4A88 → $4A8B` |
| Temperature table → divisor | `$4AEA → $0259` | `$4AF2 → $0235` | `$4AF4 → $0236` |
| FDIV instruction | `$80C1` | `$80DE` | `$7FDE` |
| Cylinder volume factor | `$4D8A` = 159 | `$4D92` = 206 | `$4D94` = 206 |
| Injector flow word | `$4D88` = 6300 | `$4D90` = 7008 | `$4D92` = 7008 |
| IDIV using injector flow | `$8102` | `$811F` | `$801F` |
| Command stores to `$3FCE` | `$8509 / $85F5` | `$8526 / $8612` | `$8426 / $8512` |
| Command store to `$3FF2` | `$8654` | `$8671` | `$8571` |

- **VE** differs in 168 of 176 open-throttle cells between BDWM and either of the others. Idle differs in 85 of 88 against BMHM and 84 of 87 comparable cells against BJKZ. A conflicting BJKZ label at `$4AAE` leaves one cell unresolved.
- **The temperature term** in BDWM matches BJKZ in all 17 cells. Both differ from BMHM in five. BDWM `$E0AD–E0B8` builds the divisor as `29824 + 128 × lookup`. The analogous blocks are `$E37F–E38A / $E2ED–E2F8`.
- **Calibration comparisons** are by raw unsigned value at the same cell index. The script compares only complete cells. It leaves conflicts unknown and excludes the lookup headers. Values for differently sized engines, sensor curves, biases and injector flow cannot be transplanted on the strength of a common instruction sequence.

## Spark, knock and idle air

**Coolant spark indexing changes in code.** All three read the coolant byte at `$06`. The lookup input changes as follows.

| Version | Preparation before lookup | Raw input to lookup | First cell |
| --- | --- | --- | --- |
| BDWM | `$A812–A81A` | `min(coolant, 244)` | `$43B1` |
| BJKZ | `$A83C–A84B` | Up to 176 unchanged. Above 176 use `2 × (min(coolant, 208) − 88)`. | `$43B0` |
| BMHM | `$A73C–A74B` | Same as BJKZ | `$43B2` |

At coolant byte 184 (about 98 °C), the inputs are 184, 192 and 192. The tables differ in 108 of 135 raw cells between BDWM and either of the other two. Even identical cell contents would be sampled differently on part of this axis. This example describes the lookup input, before interpolation or other spark terms.

**Main spark** differs in 278 of 289 open and 279 of 289 closed cells. BDWM subtracts a main bias of 28 at `$A8C3` using `$413C`. The other pair uses zero at `$413B`. Initial spark is 0 versus 11 raw counts. These are separate terms. Comparing table bytes directly as degrees would give a misleading result. [Transmission-related spark terms](code-differences.md#torque-reduction-and-spark) also differ.

**Knock** has two distinct considerations.

- `$400F` bit 3 gates the burst qualifier at `$AAF9 / $AB33 / $AA33`. BDWM can enter the MAP, TPS and delta-TPS checks at `$AB24`, latch `$6E` bit 1 and load `$0231`. The other two bypass that qualifier with their option byte. Normal knock acquisition still exists in all three. BDWM `$CC8A–CCC8` reads `$3FC8`, differences it against `$0226`, applies count and bias tables and accumulates into `$0230`.
- Coolant thresholds are 153 versus 100 raw, about 75 versus 35 °C. The low-speed RPM check uses `$63` at `$AB6B / $ABA5 / $AAA5`. BDWM uses threshold 56 while the others use 64. The filtered RPM producer at BDWM `$A744–A75B` doubles the RPM/25 word before filtering, consistent with about 700 versus 800 RPM here. The BJKZ and BMHM XDFs use a conflicting ×25 conversion for this threshold, so the comparison keeps raw counts. The speed threshold is 2 in all three. Attack differs in 17 of 17 cells, recovery in 14 of 17, minimum counts in 50 of 65, bias in 27 of 65 and delay in 14 of 65.

**Idle air** follows the P/N, drive and A/C flags in `$36`. BDWM `$9992–99AC` selects `$4F28 / $4F37` for P/N with A/C off or on, and `$4F46 / $4F55` for drive off or on. This branch order resolves conflicting drive-table captions in the source. All 60 target cells differ from the other pair.

The throttle kicker enable bit is clear in BDWM (`$4E85 = $0A`), set in BJKZ and BMHM (`$4E8D / $4E8F = $0E`). BDWM `$9FCD–9FD4` takes the disabled branch to `$A01C`. Even if enabled, it would go directly to `$9FD6`. BJKZ `$9FF3–9FFE` and BMHM `$9EF3–9EFE` also check `$3B` bit 4 and `$038F` bit 6, which can bypass the kicker under serial control. That is an extra branch in the other two versions.

## ALDL and definition compatibility

Payload positions below start at 1. Subtract one for a zero-based payload offset. The headers and checksum are excluded. For `$F4`, 34 of 63 BDWM selector words match either of the other two at the same position. For `$F5`, only 18 of the first 65 do. A moved source word can still report the same quantity.

| Item | BDWM | BJKZ | BMHM |
| --- | --- | --- | --- |
| Buffer | `$036E` | `$036C` | `$036C` |
| `$F4` Mode 1/0 descriptor | `$51E5`, 63 payload bytes | `$51ED`, 63 | `$51EF`, 63 |
| Byte 16, battery | `$520C → $00A1` | `$5214 → $00A7` | `$5216 → $00A7` |
| Byte 19, O2 | `$01F8` | `$01D4` | `$01D5` |
| Byte 45, spark high | `$3213` | `$31EF` | `$31F0` |
| Byte 56, knock retard | `$022F` | `$020B` | `$020C` |
| Byte 57, injector PW high | `$326F` | `$324B` | `$324C` |
| Byte 61, EGR position A/D | `$01D7` | `$01B3` | `$01B4` |
| `$F5` Mode 1/0 descriptor | `$53CE`, 66 payload bytes | `$53D6`, 65 | `$53D8`, 65 |
| `$F5` byte 57 | `$5447 → $012E`, 3–2 duty | `$544F → $0087`, temperature status | `$5451 → $0087`, temperature status |
| `$F5` transmission fluid temperature | Byte 66, `$00AE` | Byte 65, `$00B4` | Byte 65, `$00B4` |

The `$F4` source words in the `$3xxx` range are encoded selectors. In BDWM `$F562–F581` the code masks the high byte with `$CF` when `$50` bit 3 is clear. For example, `$326F` becomes `$026F`. The controller loads a word and stages the low byte at `$0368`. BJKZ and BMHM have the same mechanism at `$F94A / $F8B8` and stage at `$0366`. The EGR slot alone cannot establish that a wideband sensor is connected.

**A219 patch collision.** BJKZ's battery selector is at `$5214`. In BDWM this address already contains `$003D` for payload byte 20, an AFR mode byte. Editing that location to change byte 16 would overwrite the wrong item. No matching BDWM ADX or XDF accompanied the listing.

### Limits of the printed evidence

BDWM prints `FCB` for the first two `$F4` pointer words despite two-byte spacing and values `$4000 / $4001`. The scanner map retains the printed directive and interprets the intended word. In calibration data the script excludes oversized or conflicting declarations. The two VE blocks have unlabeled rows whose lengths and labels are checked against the next ORG.

Check the following against a BDWM ROM before relying on them as executable changes. `$9426` prints immediate `BITA #$08` where the other pair uses direct `BITA $08`. The RPM arithmetic at `$A6E4 / $A6EE` prints decimal 65512 and 864 where the other pair uses `$4080 / $1F80`. `$A7F7` lacks a normal address label. The [instruction comparison](compare.py) accounts for unresolved listing rows separately.
