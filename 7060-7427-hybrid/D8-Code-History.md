# D8 port code history

**GM 16147060 BAMW `$D8` → 16197427 · historical V6 R4 · 24 December 2026**

For a program counter, open the [hook list](#hook-list). For a symptom, start with [manual transmission and speed](#manual-transmission-and-speed), [fuel and EGR](#fuel-and-egr), [idle air](#idle-air), [knock and spark](#knock-and-spark) or [ALDL and trim reset](#aldl-and-trim-reset). The [hardware map](D8-7427-Hardware-Map.pdf) and [offline hardware index](D8-7427-Hardware-Index.html) give the register addresses and masks behind these edits.

**The manual-transmission changes, EGR bypass, idle-air corrections, knock window and fuel logging are already in the earliest 0.4.3 images inspected**. Two later patches add wideband capture and a broader trim reset. All inspected builds from the V3 trim-reset package through V6 R4 share the same code and ALDL layout. A tune name alone cannot date a feature.

The primary evidence is the [archived R4 assembly with raw bytes][asm]. Reconstructing all 65,536 bytes from its address comments produced the exact saved R4 image. Addresses below are hexadecimal CPU addresses. They equal file offsets in the mapped part of a 64 KiB port image. A `JSR` returns after its operand unless a routine takes a different exit. A `JMP` replaces the current path. Where it rejoins D8 is part of the change.

## Build history

The **18 distinct 64 KiB images** fall into three groups. The letters A, B and C identify matching code and descriptor layouts for this comparison. The earliest surviving image establishes when a change was already present. Earlier version numbers and individual authors are unconfirmed. See [how to identify a build](#identify-a-saved-build) for hashes and the comparison method.

| Layout | First available evidence | What distinguishes it |
|---|---|---|
| A · 0.4.3 | `0.4.3-PWlog-AFR147-BPC142-VE1.bin` and four other 0.4.3 images | Port startup and hardware helpers, manual conversion, RPM substitutes, EGR bypass, knock, `IACFIX01`, `PWLOG043` and a 59-byte Mode 1 payload. `$D6E3` still calls `$E90E` directly. |
| B · V3 wideband | `D8-v3-idle-feedback-wideband.bin` and three async variants | Adds the mux 3 capture, a 60th payload byte and a new descriptor. `$86A8` is an executable dependency inside the calibration area. |
| C · V3 trim reset onward | `D8-v3-fuel-trim-reset.bin`, V4.00–V4.03, V5, V6 and R2–R4 | Adds `$6000–$601F` and changes the call at `$D6E3`. No further code change was found in this set. The installed image was reported to be newer and remains unverified. |

### Changes between saved builds

| Compared binaries | Byte evidence and consequence |
|---|---|
| 0.4.3 V3 idle-feedback spark test → V3 wideband | 179 differing bytes. 175 in the lower ROM, two at `$86A8–$86A9` and two checksum bytes. The upper executable region stayed intact. |
| Wideband → V3 idle-async | The [original trial](README.md#async-idle-trial) changes four bytes including the checksum. The D8 sync/async selector and the custom logging helper already existed. |
| V3 idle-async-v3 → V3 fuel-trim-reset | Exactly 35 bytes differ. The wrapper occupies 32 bytes, the `JSR` operand takes two and `$8007` accounts for the last byte. The package’s `PATCH-NOTES.txt` independently identifies this hook. |
| V3 fuel-trim-reset → V4.00 | All 26 differences lie in checksum or tuning data. |
| V4.02 → V4.03 | **Byte-identical** despite the EGR-disabled name. The V4.03 `EGR-audit.txt` describes the existing bypass. |
| V4.00 → V6 R4 | All 279 differences are in `$8000–$9FFF`. The reply pointer and descriptor area match. V6 R3 → R4 likewise changes no code. |

### Evidence boundaries

- **Donor.** BAMW is the documented donor. Original operations below use the [BAMW listing][hac], [factory dispatch anchors][anchors] and [foreground contract][fg]. The original BAMW binary was unavailable. The [comparison notes](#comparison-notes) distinguish a separate BANF cross-check from direct evidence about BAMW.
- **Target.** BMHM `$31` supplies the hardware reference. Exact matches below use [factory byte evidence][bmhm]. A matching sequence establishes shared bytes. It cannot identify who wrote the surrounding routine.
- **Port.** The actual R4 bytes decide what is present. A direct path can still depend on a flag or a service request. This document covers firmware, including fixed descriptors and tables consumed by new code. It omits ordinary tuning changes, external app features and unbuilt proposals.

## Startup and execution

| Entry or patch | Original D8 behavior | Port behavior and continuation |
|---|---|---|
| `$FFFE → $F1BA → $A000` | Set reset cause, enter CPU setup | `$A000` jumps to [`$4000`][r4000]. `SEI` precedes a 17-byte match at `$4001–$4011` with BMHM `$7100–$7110`. `INIT = $03` at `$103D` moves the page. The separate [`$4043`][r4043] routine configures register direction, timer edges, priority and chip selects. |
| `$4020–$4042` | No corresponding lower-ROM workspace | Clear `$0800–$08FF`, seed `$0810 = $04` and `$0870 = $B8`, call `$421B`, jump to `$A020`. The bytes at `$A003–$A01F` are behind the reset jump. `$0000–$3FFF` file padding is unrelated to that RAM clear. |
| `$A023 → $45AA` and `$A0B2 → $45B1` | Direct `$3FFC` initialization and lamp bit set | `$45AA` passes the `$B93A` request through `$42A9` then `$45B1`. The latter also handles the error path. D8 subsequently clears request bits at `$A029/$A02C`. `$A02F–$A045` matches BMHM `$714D–$7163`, including the broad hardware clear ending **before** `$3FFA`. |
| [`$A0A4`][ra0a4] | Listing checks production ID `$D8` | `CMPA #$C7` agrees with `$8008 = $C7`. The broadcast identifier at `$8000–$8001` is `$C7B8`. The engineering-ID comparison at `$A0A8` remains. The `$E938` sum starts at `$8008` and cannot detect lower-ROM edits. |
| `$DAE3 / $DAF2 / $DAF8` | Re-enable timer mask `$60`, write control word and enter original board setup | Set mask `$20`, use `$42F2`, then jump to `$409B`, which loads `X = $3000`, clears A and returns. This avoids reapplying donor chip-select setup. Setting `$20` alone does not clear a pre-existing `$40` bit. |
| `$A3C5 →` [`$5000`][r5000] | Recompute `$0046` bit 2 inline | The helper masks interrupts around the update. It clears bit 2, sets it when `$0075 & $08` or `$0046 & $18` is nonzero, stores the result, returns it in A and jumps to `$A3D5`. This relocates an existing decision. The donor’s optional logging store at `$ECFE` now goes to `$0873` because `$5000` holds code. |

D8 keeps its `$A316` TOC3 schedule, `$0333` increment, `$A42C` dispatcher and **all 16 words** at `$A473–$A492`. Changes at the slot bodies still alter their work. For example, slot 8 enters `$DE9D` for knock, slot 9 enters `$DEFC` for EGR state clearing and slot 11 enters `$E012` for speed clearing. The factory-test branch at `$A327 → $EFF6` can bypass the ordinary foreground path.

## Manual transmission and speed

### Removing work from the scheduler

| Site | Bypassed donor work | Surviving path |
|---|---|---|
| `$A331` and `$D616` | Force-motor duty `$A494` and transmission output service `$D736` | Both call [`$5400`][r5400]. The second call is after `$D61A` and `$D681`. The service and serial code before it still runs when admitted. |
| `$A409`, `$AB12` | `JSR $CCC5` and `JSR $C3D2` | Each call became three NOPs. The latter removes the motion, shift and pressure group from that route. D8 still calls `$AE2A` at `$AB0F`. |
| `$B823 →` [`$54AF`][r54af] | Original input, driver feedback, gearing, VSS, transmission temperature, force motor, ratio/slip and fallback sequence | Only `JSR $BA85` and `JSR $C0E8` remain here, then RTS. At `$BB60` an RTS replaces `JSR $BCC8`, cutting off the transmission TPS fallback, filtering and related processing. Engine TPS still has its own producer at `$EB33`. ADC sampling of `$019B` can still occur. |
| `$A773 → $A77D`, `$DAA4 → RTS` | Optional `$D9FE` governor call and tail jump to `$D80B` | The pump-voltage acquisition at `$DA89` is still reachable. `$DA91` changes its single-channel command from `$00` to `$01`. |
| `$B133–$B141` | Decode `$0071 & $1C` for Park/Neutral | `$B133` clears `$0040 & $18`. `$B136` jumps to `$B141`, which retains the A/C test. The separate brake test still reads `$0071`. |
| `$E012 →` [`$5483`][r5483] | Filter raw VSS and derive the table input | Clear all five bytes `$015F–$0163` and return. The same helper runs from `$5400`. The displaced speed paths are still visible in the ROM. |

### What the cleanup routine actually changes

1. **Every entry.** `$5408–$5428` masks OC2 in `$3022`, clears `$0044 & $45` and `$0040 & $10`, removes mask `$61` from `$0070` and `$0802`, and zeros `$00CB` and `$00F0–$00F3`.
2. **When the marker differs from `$B6`.** `$5429–$5467` applies the nine masks at `$5388–$5390` to each of `$0019–$0021`, `$0022–$002A`, `$0047–$004F` and `$00BF–$00C7`. `$E952` recomputes the diagnostic checksum over `$0019–$003C`. The caller stores it in `$003D` and sets `$08A0 = $B6`. The startup RAM clear resets this marker.
3. **After either branch.** Copy `$5383` to `$08A1`. Clear `$0004.6`, `$0043.7` and `$00E8.4`, then call `$5483` and `$5493`. The `$0043.6` optional-extension flag is a **different bit**.

The cleanup mask is a separate copy. It matches `$8574–$857C` in R4. In the saved V6 R2, `$8574` and `$8577` differ while the lower copy stays fixed. Editing diagnostic enable data cannot by itself change which bits this cleanup preserves.

**OC2 remains partially active.** `$A38D` still calls `$A60B`. At `$A61D/$A61F` it can schedule `$3018` and enable `$3022.6` again. `$A644/$A64C/$A673` still touch `$3020` and `$A679` can write `$300B`. The `$FFE6` vector now points to [`$54F1`][r54f1], which masks and acknowledges OC2 and returns by RTI. The old `$ED0E` handler remains in the file. `$A622/$F149` set `$0830.7` through `$40C4` while `$F0F7` clears `$0830.6` through `$40D3`.

### Where speed and range were removed from decisions

| R4 site | Decision now made |
|---|---|
| `$A6F9 → $A703`, `$A724 → $A72C` | Omit the TCC contribution and VSS comparison in the state/filter-delay path. A/C, TPS and RPM comparisons remain. |
| `$A904 → $A911` | Skip the vehicle-speed overspeed test. The preceding engine-speed limit can still set `$0063.4` at `$A90B`. |
| `$A91F–$A922`, `$A974 → $A97F` | Remove the Park/Neutral branch and the VSS qualification from deceleration fuel cut. The temperature, load, TPS, RPM and delay logic still affects admission. |
| `$AB90/$AB93` and `$AD2E/$AD31` | Replace `$015F` versus `$82BA` with the RPM byte `$00DE` versus `$5382` for open-loop idle and idle BLM selection. `$AB96` uses **greater than**. `$AD34` uses **greater than or equal**. At equality only the latter branches. TPS and other RPM gates still apply. |
| `$ACAA → $ACB2` | Bypass the `$82F0` road-speed test before the cold power-enrichment subtraction. Earlier coolant and RPM conditions remain. |
| `$E643 → $E662`, `$E67D → $E69E` | Skip the cold Park-to-Drive countdown, its `$003F.3` set and the reload of `$0221`. Air/fuel decay still executes. Do not equate this bit with the async selector `$003F.4`. |

## Fuel and EGR

**What remains D8.** The `$AA5B–$AA8C` threshold decision selects sync or steady async. The async branch adds to `$0208`, issues a zero sync request at `$AA87` and joins `$AAA9`. That path combines `$0208` with `$01F1` and tests `$82FD/$82FF`. The normal dispatch at `$AABE` and capped dispatch at `$AAD1` both lead to `$AAE7`. Below the dispatch threshold the code takes `$AB02` instead. The idle-async tune changes when these branches run. The following executable changes affect what gets published or recorded.

| Path | Custom behavior |
|---|---|
| `$AA55/$AA87/$AAA2 →` [`$42BE`][r42be] | Save the sync request in `$0820` before conditionally writing `$3FCE`. The three callers include shutoff, steady async and normal sync. The factory-cycle caller `$F06A` shares this helper. |
| `$AABE/$AAD1 →` [`$42D8`][r42d8] | Save the actual command word including bias at `$0822` before conditionally writing `$3FF2`. This is distinct from the pre-bias value at `$0206`. |
| `$AAF2/$AAFA → $42F2 → $428B →` [`$45E0`][r45e0] | Save the pre-merge request at `$0840`. D8 clears then sets high-byte bit 2 for the async edge. The final writer also inserts serial and lamp bits. The engine-off write at `$DAF2` uses the same merge. |
| `$AAFD →` [`$5A00`][r5a00] | Replace an inline flag set with accounting, then replay `BSET $3E,#$80` at `$5A28`. Return to `$AB00`. Count dispatches, not scheduler calls. |
| `$A8CE` | Move the VE monitor store from `$0448` to `$08C8`. The scanner copies it to `$08A4` at `$5B65`. |

### EGR removal spans five decisions

| Function | Port path |
|---|---|
| Fuel constant | `$ADE7 →` [`$54B6`][r54b6] loads the base byte from `$82CD`, zeros B, writes the pair to `$0201`, and pushes A for the original code at `$AE16`. This skips the EGR table at `$834F` **and the old smoothing step**. Barometric multiplication remains. |
| Spark | `$B574/$B575` clear A and B. `$B576 → $B58C` stores zero at `$0184–$0185` instead of running the EGR spark lookup and filter. |
| State | `$DEFC →` [`$5493`][r5493] returns after clearing `$01A0/$01A1`, `$0184/$0185`, `$01C8–$01CA` and the masked bits `$65 & $F0` and `$E9 & $1D`. `$5400` also calls this routine. |
| Output | `$DBE5 →` [`$54C1`][r54c1] forces X to `$D000` and jumps to `$DBF4`. That store goes to `$0836`, even when a previous service branch selected a duty. Factory-cycle requests also end in RAM. |
| Diagnostics | `$E16D → $E275` skips the governor and EGR diagnostic region, including the Error 32 test. The MAP test at `$E275` remains. Changing the EGR enable bit or table alone cannot reconnect these paths. |

## Idle air

The ASCII marker `IACFIX01` at `$57F0` is already present in layout A. The added state consists of two saved base references, a qualification count and a validity marker. The ordinary D8 controller still computes a target at `$0009` and steps a software position at `$0008`. These are different from the saved references.

| Hook | What changes | Where D8 resumes |
|---|---|---|
| `$B1B5 →` [`$5600`][r5600] | Save the incoming normal base in `$0007` and `$08B0`. Set `$0120` and `$08B1` to the saturated sum of the base and `$85D3`. Clear `$08B2` and set `$08B3 = $A1`. | `$B1C1` with the A/C base in A. The separate startup store at `$A10F` alone does not establish this marker. |
| `$DC40 →` [`$5620`][r5620] | On an eligible pass increment `$08B2` up to eight. At eight and on later eligible passes, lower each reference to its corresponding current base if that base is smaller. Failures clear the count. | `$56A2 → $54DC`, also on failure. |
| [`$54DC`][r54dc] | Clear `$012A` only when `$00DF` exceeds the saturated sum of `$012D` and `$5380`. This replaces a VSS test. | `$DC4B` looks up the next desired speed. The comparison uses the previous target. |
| `$DE29 →` [`$56A5`][r56a5] | Select normal or A/C with `$0040.3`. Below saved reference + 2, increment the selected base. At or above that limit, increase temporary air `$012B` only if `$0009 < $85ED` and `$012B < $FF`. | `$DE43`. Without the marker, use the original increment paths `$DE2D/$DE36`. |
| `$DD91 →` [`$56EE`][r56ee] | At or below saturated target + `$5380`, take `$DD9D`. Above it, apply the marker, state, TPS and adder gates. Decrement the selected base only above its saved reference. | `$DE43` after decrement or `$DD96` on the other overspeed exits. |

The eight-pass test requires `$08B3 = $A1`, `$0073.7` set, and `$005B.4`, `$0063.3`, `$003F.3`, `$0040.7` and `$0046.4` clear. TPS `$016A` must be at or below `$85D8`. Bytes `$012C/$0121/$0123/$0125/$012B` must all be zero. The target must be nonzero and `$00DF` within the tolerance at `$85DF` on either side of `$012D`, with the bounds clipped to a byte. The decrement path has its own gates. It does not require eight new passes.

**Other in-place edits.** `$B20C → $B213` keeps the `$85FD` throttle-follower scale. `$B2DE → $B2E8` skips the Park/Neutral subtraction at `$85E9` while retaining the `$012A` trim. `$DC91 → $DC99` keeps the RPM input for decay, and `$DCC9/$DCCC` substitute `$00DE/$5381` for `$0161/$8600`. `$DDC0 → $DDF2` skips the hot Park/Neutral threshold. The original `$DE43` reconciliation still adjusts the bases on other paths. The “+2” rule applies to one increment path only.

## Knock and spark

**Signal path.** The external IRQ opens the window. Output compare 1 (OC1) processes the hardware count. D8 consumes a software total and retains its own downstream spark arithmetic. The analog diagnostic samples a separate signal. The two paths can disagree.

| Entry | Action |
|---|---|
| `$FFF2 →` [`$4472`][r4472] | Seed the previous count `$0890` from `$3FC8` once using `$0896.3`. A second IRQ while `$0896.0` is set latches bit 4. Schedule TOC1 as `TCNT + word[$5200 + (($00DE >> 1) & $FE)]`. Acknowledge and enable OC1, pulse `$3062.6`, mark pending, increment `$0898`, RTI. |
| `$FFE8 →` [`$44CB`][r44cb] | Acknowledge and mask OC1, clear pending, increment `$0897`. Update `$0890` and limit the unsigned 16-bit count difference to 255 in `$0893`. Re-read `$00DE` and use `$00DE >> 2` as the index. At or below threshold set `$0894` to zero. Above threshold, saturate the excess plus addend into `$0894` and saturating-add it to `$0892`. RTI. |
| `$B604 →` [`$4523`][r4523] | Replace the raw count read. With interrupts masked, copy `$0892` to `$0899`, add it to the wrapping word `$089A` and clear `$0892`. Return the total in D. `$B609` subtracts prior `$0193`. `$B625` saves the new total. The serial snapshot shows this accumulated value. |
| `$B611 → $B624`, `$B637 → $B63F`, `$B6B8 → $B6D9` | Bypass the old restart/count test, the road-speed escape from the RPM check and the timed test-spark addition. The battery and fault fallback at `$B646–$B656`, retard state at `$0198` and downstream limits remain. |
| `$DEBF →` [`$4540`][r4540] | When `$8577.4` is set, sample mux 0 via `$40E2/$40F3`. A completed sample goes to `$0895` and increments `$089C`. An out-of-range value or timeout feeds the `$0197` counter and `$00E9.6` fault path. A valid in-range sample clears them. |
| `$E2E8 → $E380` | Skip the donor active knock test, clear `$01CB` and still evaluate `$00E9 & $60` for the Error 43 reporting path at `$E384`. The earlier EST/Error 42 check is separate. |

### Five tables with exact BMHM counterparts

| Purpose | BMHM `$31` | R4 | Consumer |
|---|---|---|---|
| Window delay, 64 words | `$465D–$46DC` | [`$5200`][r5200]–`$527F` | `$449E/$44A4` |
| Count threshold, 64 bytes | `$45DB–$461A` | [`$5280`][r5280]–`$52BF` | `$44FF/$4503` |
| Count addend, 64 bytes | `$461C–$465B` | [`$52C0`][r52c0]–`$52FF` | `$4507/$450B` |
| Attack, 17 bytes | `$4594–$45A4` | [`$5300`][r5300]–`$5310` | `$B659/$B660` |
| Recovery, 17 bytes | `$45A5–$45B5` | [`$5311`][r5311]–`$5321` | `$DEA1/$DEA8` |

All **290 bytes** match. For attack and recovery, D8 formerly loaded `$817E/$8189` and called `$EBE1`, which uses a leading limit byte and an input offset. R4 calls `$EC08` directly on the 17-point tables, using `$00DE`. A pointer change alone would make the old lookup treat the first data byte as a limit. The interrupt routines themselves are port code. Matching data cannot establish sensor response or actual window timing.

## ALDL and trim reset

### What the scanner is reporting

The marker `PWLOG043` at `$5FF0` and the accounting routine at [`$5A00`][r5a00] predate the wideband patch. After the two strobe requests, `$5A00` increments the wrapping 16-bit dispatch count at `$08B4`, copies `$0822` into `$08B6` and adds that word into the wrapping 32-bit total at `$08B8–$08BB` with carry. There is no per-frame clear. The last command persists between shots. These values count **software requests**, including a request whose physical write the output gate suppressed.

The donor stored X at `$0282` when beginning transmission. Both `$ED6C` (scheduled) and `$EFC5` (response) now call [`$5A2C`][r5a2c], which performs that store first. It builds a snapshot with interrupts masked **only when X matches the selected descriptor**. Other pointers go straight to the restore at `$5A3A`. This is a fixed field list. The scheduled selector at `$ED55` still uses the zero-filled table at `$8666` in R4. Having both call sites does not establish an enabled periodic broadcast.

| Layout | F4 Mode 1 pointer at `$86A8` | Snapshot comparison at `$5A35` | Exit at `$5B8C` | Payload |
|---|---|---|---|---|
| A | `$86C7` | `CPX #$86C7` | `JMP $5A3A` | 59 data bytes |
| B and C | `$5C50` | `CPX #$5C50` | `JMP $5C30`, then `$5A3A` | 60 data bytes, 64 bytes with header and checksum |

The original [BAMW field list][aldata] uses a mixture of direct sources and encoded addresses. Layout A replaces the 59 words at `$86D0–$8745` with snapshot pointers. The new descriptor at [`$5C50`][r5c50] has header `00 00 F4 80 3D 02 8C 02 8C`. Its first 59 pointers equal the port list at `$86D0`. Only the last one adds `$08AE`. The old list is still visible in R4. The receive path under `$EEED/$EF41` selects the descriptor, so editing only the old list would miss the R4 reply.

<details>
<summary>Mode 1 payload map · zero-based hexadecimal offsets, before framing</summary>

The first 48 data bytes read `$08D0–$08FF`. The next 11 read `$08A2–$08AC`. The final byte in B/C reads `$08AE`. Word sources are big-endian.

| Offset | Snapshot source and meaning |
|---|---|
| `00–04` | `$8000–$8001` ID, `$0203` inverse coolant, `$0006` IAC mode, `$0008` position |
| `05–09` | `$0019–$001C`, then `$001D & $3F` plus `$0020.7` in bit 7 and `$001F.3` in bit 6 |
| `0A–0D` | `$0820` sync request and `$08B6` last async dispatch, two bytes each |
| `0E–12` | `$0051` coolant, `$019E` battery, `$019D` TPS, `$019A` MAP, `$019F` narrowband |
| `13–14` | `$08B4` async dispatch counter |
| `15–1C` | `$005B, $0073, $0074, $0071, $0063, $015A, $0210, $003F` in that order |
| `1D` | Bits 7 and 5 from `$003E`, bit 6 from `$4FF0.0`, bit 4 from `$0040.3`, bits 3 and 2 from `$0006.6` and `$0006.7` respectively, bits 1 and 0 from `$0004` |
| `1E–21` | `$0009` IAC target, `$012B` temporary correction, `$00B4` pump voltage, `$00DE` engine speed |
| `22–27` | `$0176–$0177` reference period, then `$08B8–$08BB` cumulative async command |
| `28–2F` | `$012E` idle speed request, `$016A` scaled TPS, then words `$0208` async accumulator, `$0180` spark, `$0193` processed knock total |
| `30–36` | `$01A2` INT, `$0200` fuel constant, `$08C8` VE, word `$01F1`, `$0007` normal IAC base, `$01FD` current BLM |
| `37–3A` | `$01FE` desired AFR, word `$0204` previous BPW copy, `$0211` correction |
| `3B` | B/C only. `$08AD → $08AE` wideband ADC byte |

</details>

### Wideband capture in layout B

At [`$410B`][r410b], `86 07 BD 40 E2` becomes `BD 5C 00 01 01`. Instead of immediately selecting mux 7, [`$5C00`][r5c00] selects mux 3 on the reported EGR-pintle input, requests single-channel `$01`, and copies ADR4 at `$3034` into `$08AD` on success. Timeout skips the store, so a stale value can persist. Both exits clear `$0811` and tail-jump to `$40E2` with selector 7. D8 resumes at `$410E`, crosses two NOPs and begins the coolant conversion at `$4110`.

[`$5C30`][r5c30] copies `$08AD` to `$08AE` for the selected snapshot. This change adds observation only. The normal narrowband sample at `$4148 → $019F` still feeds D8, and `$5AAB` copies it to the independent field at offset `$12`. No wideband feedback branch was identified in this image.

### Expanded trim reset in layout C

The V3 fuel-trim-reset package changes [`$D6E3`][rd6e3] from `BD E9 0E` to `BD 60 00`. The donor Mode 4 checks remain. The path tests `$0045.0`, `$02AE = $04` and `$02B1.4`. The `$00E2.4` latch prevents a second reset until the request is released. The package’s ADX macro asserts and releases that request.

| Writer | State after the call |
|---|---|
| [`$6000`][r6000] calls the original `$E90E` | All 16 BLM cells `$0232–$0241` become `$80`. |
| `$6005/$6008` | Current BLM `$01FD` and INT `$01A2` become `$80`. |
| `$600D` | `$0167` becomes `$66`. The low filter byte `$0168` remains untouched. |
| `$6011/$6014/$6017/$601A` | Clear `$020A`, `$021E`, `$0210` and `$0220`, which hold integrator timing, proportional state, correction and duration. |
| `$601D–$601F` | Return A = `$80`. `$D6E6` sets the latch. `$D6EB` clears it on release. |

The startup call at `$A100` and the separate call at `$ADDE` still go directly to `$E90E`. The wrapper leaves the cell selector `$01FC` alone. Trouble-code erasure is a separate donor path at `$D6EE–$D709` through `$E95F`, with its own `$00E2.7` latch. A trim reset does not implicitly invoke that eraser.

## Board interface and retained code

The [hardware map](D8-7427-Hardware-Map.pdf) gives the full ADC matrix and bit masks. The dependencies below explain how a D8 operation reaches the board.

| Chain | What to preserve when following the code |
|---|---|
| `$E8A5 → $4105`, `$E8EC → $40E2` | `$40E2` merges the selector into `$3008` bits 3–5. `$40F3` is a bounded conversion poll. Baseline routing already moves coolant to mux 7, selects the mode voltage in ADR2 and keeps TPS/MAP/narrowband under `$14`. The separate pump read uses `$E8D9`. |
| `$A38A → $429A` | The wrapper calls `$4152` before tail-jumping to `$EAC3` at `$429D`. `$4152` merges `$3060` feedback into the low nibble of `$0800`, copies `$3064` to `$0804`, calls both writers and publishes the preceding `$0807.0` to `$3067`. `$EAC3` stages the next switch value. `$0871/$0872` count ADC passes and port samples. |
| `$4183 → $43D0`, `$428B → $45E0` | Port refresh starts with the live `$3FFC` word. `$42A9/$42F2` take incoming X/D requests. The final writer replaces low-byte bits 2 and 3 from `$0800.7` and inverted `$0800.5`. Async uses **high-byte** bit 2. Do not equate the pre-merge copy at `$0840` with the final word. |
| `$421B →` [`$43F0`][r43f0] | The board writer preserves knock bit `$3062.6` while merging IAC mask `$1C`. `$0800.4` supplies EST bypass at `$3060`. The pump on/off helpers `$40A0/$40B2` update `$0810.2` and invoke this writer for `$306F`. `$0874–$0877` record gate state and output requests. |
| `$4FF0.0` | Clear in R4. When set, command helpers skip ordinary writes. The alternate branch at `$4437` clears outputs and the seven command words on refresh, preserving `$3062.6`. The shared writer suppresses the strobe. Spark arithmetic helpers `$4305/$431F/$4353` switch to RAM sources. |
| Fuel, spark and factory-cycle calls | Sync, async, dwell, preload, dwell correction, fire correction and offset requests occupy the consecutive words `$0820–$082C`. The corresponding hardware words are `$3FCE, $3FF2, $3FDC, $3FE4, $3FE6, $3FE8, $3FF6`. |
| `$EDA1/$EFDB` and `$EDDF` | `$4197` asserts the serial request, `$41AC` releases it. The timeout clear at `$D63E` acts on RAM. Likewise `$B400` clears the bypass request in RAM before SWI at `$B408`. Neither instruction itself writes the board. |
| `$E9D3–$E9DB` | Read `$3066`, invert bit 7, write it back. All nine bytes match BMHM `$F3E4–$F3EC`. Physical function remains a board question. |
| Service and unused outputs | `$4008/$400C/$400E` requests now end at `$0808/$080C/$080E`. `$3FD4/$3FD6/$3FD8` requests go to `$0832/$0834/$0836`. Startup still clears the latter hardware addresses. `$E735` reads `$088D` in place of `$040D`. |

### Code left behind and unresolved calls

- `$4186–$4196`, `$421E–$428A` and `$428E–$4299` follow unconditional redirects. `$42A0–$42A8` also lies outside the traced paths. `$54C7–$54DB` contains an alternate overspeed decision, but `$DD91` now reaches `$56EE`. No caller for the older decision was established. None of these observations establishes free space.
- The inherited extension calls are `$AD1A→$5800`, `$B2F8→$5803`, `$ECF9→$5806`, `$D836→$5809`, `$ED0A→$580C`, `$B723→$580F`, `$B5E5→$5812`, `$DD28→$5815`, `$DFC8→$5818` and `$A3C2→$581B`. Nine test `$0043.6`. `$ED0A` requires the word `$7E58` at `$5800`. All 512 bytes at `$5800–$59FF` are `$FF` in the saved port images. `$D836/$DFC8` are outside the rooted R4 walk. These are separate from the 59 transfers into implemented port routines.
- The indexed call at `$A437` is covered by the 16 dispatch entries. The target at `$F033` comes from RAM `$02AE–$02AF`. No fixed ROM target is assumed. The literal `C7B8` at `$4FE0` is an identifier. A marker by itself supplies no execution evidence.

## Hook list

In R4, **44 JSRs and 15 JMPs enter 45 distinct implemented lower-ROM destinations**. Three interrupt vector words also select lower-ROM code. All of the following upper hooks are present in layout A except `$D6E3 → $6000`. The wideband patch changes the code behind existing entries and the Mode 1 pointer.

Click a PC or target to open its exact line in the pinned R4 listing. The donor column links to the BAMW source line for the first displaced operation. Some jumps skip entire routines.

| Vector | Earlier reference | R4 handler | Function |
|---|---|---|---|
| [`$FFE6`][rffe6] | `$ED0E` in BAMW anchors | [`$54F1`][r54f1] | OC2 acknowledge and disable |
| [`$FFE8`][rffe8] | `$F1C0` in BANF | [`$44CB`][r44cb] | OC1 count processing |
| [`$FFF2`][rfff2] | `$F1A7` in BANF | [`$4472`][r4472] | External IRQ window setup |

| PC | Donor listing | R4 bytes | Destination | Purpose or exit |
|---|---|---|---|---|
| [`$A000`][ra000] | [`LDS #$03FF`][da000] | `7E 40 00` | JMP [`$4000`][r4000] | Reset setup → `$A020` |
| [`$A023`][ra023] | [`STX $3FFC`][da023] | `BD 45 AA` | JSR [`$45AA`][r45aa] | Startup control word and lamp |
| [`$A0B2`][ra0b2] | [`BSET 0,X,#$20`][da0b2] | `BD 45 B1` | JSR [`$45B1`][r45b1] | Lamp request |
| [`$A124`][ra124] | [`STAB $4002`][da124] | `BD 42 0E` | JSR [`$420E`][r420e] | Port B from B |
| [`$A331`][ra331] | [`JSR $A494`][da331] | `BD 54 00` | JSR [`$5400`][r5400] | Cleanup in TOC3 |
| [`$A360`][ra360] | [`BSET 8,X,#$04`][da360] | `BD 40 A0` | JSR [`$40A0`][r40a0] | Pump on |
| [`$A38A`][ra38a] | [`JSR $EAC3`][da38a] | `BD 42 9A` | JSR [`$429A`][r429a] | Refresh → `$EAC3` |
| [`$A3C5`][ra3c5] | [`LDAA $0046`][da3c5] | `7E 50 00` | JMP [`$5000`][r5000] | Mode bit → `$A3D5` |
| [`$A622`][ra622] | [`BSET $20,X,#$80`][da622] | `BD 40 C4` | JSR [`$40C4`][r40c4] | Set timer shadow bit 7 |
| [`$AA55`][raa55] | [`STD $3FCE`][daa55] | `BD 42 BE` | JSR [`$42BE`][r42be] | Sync shutoff |
| [`$AA87`][raa87] | [`STD $3FCE`][daa87] | `BD 42 BE` | JSR [`$42BE`][r42be] | Zero sync on steady async |
| [`$AAA2`][raaa2] | [`STD $3FCE`][daaa2] | `BD 42 BE` | JSR [`$42BE`][r42be] | Normal sync |
| [`$AABE`][raabe] | [`STD $3FF2`][daabe] | `BD 42 D8` | JSR [`$42D8`][r42d8] | Normal async |
| [`$AAD1`][raad1] | [`STD $3FF2`][daad1] | `BD 42 D8` | JSR [`$42D8`][r42d8] | Capped async |
| [`$AAF2`][raaf2] | [`STD $3FFC`][daaf2] | `BD 42 F2` | JSR [`$42F2`][r42f2] | Strobe low |
| [`$AAFA`][raafa] | [`STD $3FFC`][daafa] | `BD 42 F2` | JSR [`$42F2`][r42f2] | Strobe high |
| [`$AAFD`][raafd] | [`BSET $003E,#$80`][daafd] | `BD 5A 00` | JSR [`$5A00`][r5a00] | Dispatch log and flag |
| [`$ADE7`][rade7] | [`LDAA $82CD`][dade7] | `7E 54 B6` | JMP [`$54B6`][r54b6] | Base fuel constant → `$AE16` |
| [`$B1B5`][rb1b5] | [`STAA $0007`][db1b5] | `7E 56 00` | JMP [`$5600`][r5600] | Seed idle references → `$B1C1` |
| [`$B3EE`][rb3ee] | [`BCLR 8,X,#$04`][db3ee] | `BD 40 B2` | JSR [`$40B2`][r40b2] | Pump off |
| [`$B604`][rb604] | [`LDD $3FC8`][db604] | `BD 45 23` | JSR [`$4523`][r4523] | Drain knock counts |
| [`$B754`][rb754] | [`ADDD $3FF6`][db754] | `BD 43 05` | JSR [`$4305`][r4305] | Add fire offset |
| [`$B761`][rb761] | [`SUBD $3FF6`][db761] | `BD 43 1F` | JSR [`$431F`][r431f] | Subtract fire offset |
| [`$B767`][rb767] | [`STD $3FE8`][db767] | `BD 43 39` | JSR [`$4339`][r4339] | Fire correction |
| [`$B76D`][rb76d] | [`ADDD $3FDC`][db76d] | `BD 43 53` | JSR [`$4353`][r4353] | Add dwell |
| [`$B777`][rb777] | [`STD $3FE6`][db777] | `BD 43 6D` | JSR [`$436D`][r436d] | Dwell correction |
| [`$B77D`][rb77d] | [`STX $3FDC`][db77d] | `BD 43 87` | JSR [`$4387`][r4387] | Dwell command |
| [`$B785`][rb785] | [`STD $3FF6`][db785] | `BD 43 9C` | JSR [`$439C`][r439c] | Fire offset |
| [`$B7E9`][rb7e9] | [`STX $3FE4`][db7e9] | `BD 43 B6` | JSR [`$43B6`][r43b6] | Dwell preload |
| [`$B823`][rb823] | [`JSR $B845`][db823] | `7E 54 AF` | JMP [`$54AF`][r54af] | Analog and coolant only → RTS |
| [`$D616`][rd616] | [`JSR $D736`][dd616] | `BD 54 00` | JSR [`$5400`][r5400] | Cleanup after service |
| [`$D6E3`][rd6e3] | [`JSR $E90E`][dd6e3] | `BD 60 00` | JSR [`$6000`][r6000] | Mode 4 trim reset, layout C |
| [`$DAF2`][rdaf2] | [`STD $3FFC`][ddaf2] | `BD 42 F2` | JSR [`$42F2`][r42f2] | Engine-off control |
| [`$DAF8`][rdaf8] | [`CLRA`][ddaf8] | `7E 40 9B` | JMP [`$409B`][r409b] | Skip donor board init → RTS |
| [`$DBE5`][rdbe5] | [`LDX #$F000`][ddbe5] | `7E 54 C1` | JMP [`$54C1`][r54c1] | EGR placeholder → `$DBF4` |
| [`$DC40`][rdc40] | [`LDAA $0161`][ddc40] | `7E 56 20` | JMP [`$5620`][r5620] | Idle qualification → `$54DC` → `$DC4B` |
| [`$DD91`][rdd91] | [`LDAA $0161`][ddd91] | `7E 56 EE` | JMP [`$56EE`][r56ee] | Overspeed → `$DD96`/`$DD9D`/`$DE43` |
| [`$DE29`][rde29] | [`BRCLR $0040,#$08,$DE36`][dde29] | `7E 56 A5` | JMP [`$56A5`][r56a5] | Base or temporary air → `$DE43` or donor increment |
| [`$DEBF`][rdebf] | [`LDAA $8577`][ddebf] | `7E 45 40` | JMP [`$4540`][r4540] | Knock voltage → RTS |
| [`$DEFC`][rdefc] | [`LDX #$81A8`][ddefc] | `7E 54 93` | JMP [`$5493`][r5493] | Clear EGR state → RTS |
| [`$E012`][re012] | [`LDD $0162`][de012] | `7E 54 83` | JMP [`$5483`][r5483] | Clear VSS state → RTS |
| [`$E8A5`][re8a5] | [`LDX #$1000`][de8a5] | `7E 41 05` | JMP [`$4105`][r4105] | ADC scan → RTS |
| [`$E8EC`][re8ec] | [`BCLR 8,X,#$38`][de8ec] | `7E 40 E2` | JMP [`$40E2`][r40e2] | Select mux → RTS |
| [`$EACD`][reacd] | [`STAB $4000`][deacd] | `BD 41 D4` | JSR [`$41D4`][r41d4] | Port A from B |
| [`$EAD5`][read5] | [`STAA $4002`][dead5] | `BD 42 01` | JSR [`$4201`][r4201] | Port B from A |
| [`$ED6C`][red6c] | [`STX $0282`][ded6c] | `BD 5A 2C` | JSR [`$5A2C`][r5a2c] | Scheduled snapshot gate |
| [`$EDA1`][reda1] | [`BSET 0,X,#$80`][deda1] | `BD 41 97` | JSR [`$4197`][r4197] | Transmit request |
| [`$EDDF`][reddf] | [`BCLR 0,X,#$80`][deddf] | `BD 41 AC` | JSR [`$41AC`][r41ac] | Release transmitter |
| [`$EFC5`][refc5] | [`STX $0282`][defc5] | `BD 5A 2C` | JSR [`$5A2C`][r5a2c] | Reply snapshot gate |
| [`$EFDB`][refdb] | [`BSET 0,X,#$80`][defdb] | `BD 41 97` | JSR [`$4197`][r4197] | Transmit request |
| [`$F06A`][rf06a] | [`STD $3FCE`][df06a] | `BD 42 BE` | JSR [`$42BE`][r42be] | Factory • Sync command |
| [`$F073`][rf073] | [`STX $3FDC`][df073] | `BD 43 87` | JSR [`$4387`][r4387] | Factory • Dwell command |
| [`$F07F`][rf07f] | [`STD $3FF6`][df07f] | `BD 43 9C` | JSR [`$439C`][r439c] | Factory • Fire offset |
| [`$F0A4`][rf0a4] | [`STAB $4002`][df0a4] | `BD 42 0E` | JSR [`$420E`][r420e] | Factory • Port B from B |
| [`$F0BA`][rf0ba] | [`STAA $4000`][df0ba] | `BD 41 C1` | JSR [`$41C1`][r41c1] | Factory • Port A from A |
| [`$F0C4`][rf0c4] | [`STAA $4002`][df0c4] | `BD 42 01` | JSR [`$4201`][r4201] | Factory • Port B from A |
| [`$F0CE`][rf0ce] | [`STAA $1008`][df0ce] | `BD 41 E7` | JSR [`$41E7`][r41e7] | Factory • Mux and pump |
| [`$F0F7`][rf0f7] | [`BCLR $20,X,#$40`][df0f7] | `BD 40 D3` | JSR [`$40D3`][r40d3] | Factory • Clear timer shadow bit 6 |
| [`$F149`][rf149] | [`BSET $20,X,#$80`][df149] | `BD 40 C4` | JSR [`$40C4`][r40c4] | Factory • Set timer shadow bit 7 |

<details>
<summary>Other upper-ROM edits · direct branches, operands and code left outside the traced path</summary>

The first table lists the other changed operations at instruction starts shared by R4 and the BANF control image, apart from the routine address substitutions grouped below. “Earlier” is **BANF** here. Compare the [BAMW source review][review] for donor attribution. Addresses identify instructions, including the opcode before a changed operand.

| PC | Earlier operation | R4 operation |
|---|---|---|
| [`$A0A4`][ra0a4] | `CMPA #$D8` | `CMPA #$C7` |
| [`$A409`][ra409] | `JSR $CCC5` | `NOP` |
| [`$A6F9`][ra6f9] | `TST $800D` | `JMP $A703` |
| [`$A724`][ra724] | `LDAB $015F` | `JMP $A72C` |
| [`$A773`][ra773] | `LDAA $800D` | `JMP $A77D` |
| [`$A904`][ra904] | `LDAB $015F` | `JMP $A911` |
| [`$A91F`][ra91f] | `BRSET $40,#$10,$A956` | `NOP` |
| [`$A974`][ra974] | `BRSET $04,#$40,$A97F` | `JMP $A97F` |
| [`$AB12`][rab12] | `JSR $C3D2` | `NOP` |
| [`$AB90`][rab90] | `LDAA $015F` | `LDAA $DE` |
| [`$AB93`][rab93] | `CMPA $82BA` | `CMPA $5382` |
| [`$ACAA`][racaa] | `LDAA $015F` | `JMP $ACB2` |
| [`$AD2E`][rad2e] | `LDAA $015F` | `LDAA $DE` |
| [`$AD31`][rad31] | `CMPA $82BA` | `CMPA $5382` |
| [`$B136`][rb136] | `LDAA $71` | `JMP $B141` |
| [`$B20C`][rb20c] | `BRCLR $40,#$10,$B213` | `BRA $B213` |
| [`$B2DE`][rb2de] | `BRCLR $40,#$10,$B2E8` | `BRA $B2E8` |
| [`$B576`][rb576] | `BRCLR $65,#$80,$B58C` | `BRA $B58C` |
| [`$B611`][rb611] | `LDX $0142` | `JMP $B624` |
| [`$B637`][rb637] | `LDAA $015F` | `JMP $B63F` |
| [`$B659`][rb659] | `LDX #$817E` | `LDX #$5300` |
| [`$B660`][rb660] | `JSR $EBE1` | `JSR $EC08` |
| [`$B6B8`][rb6b8] | `LDAA $01CB` | `JMP $B6D9` |
| [`$BB60`][rbb60] | `JSR $BCC8` | `RTS` |
| [`$DA91`][rda91] | `LDAA #$00` | `LDAA #$01` |
| [`$DAA4`][rdaa4] | `JMP $D80B` | `RTS` |
| [`$DAE3`][rdae3] | `BSET $22,X,#$60` | `BSET $22,X,#$20` |
| [`$DC91`][rdc91] | `TST $800C` | `JMP $DC99` |
| [`$DCC9`][rdcc9] | `LDAB $0161` | `LDAB $DE` |
| [`$DCCC`][rdccc] | `CMPB $8600` | `CMPB $5381` |
| [`$DDC0`][rddc0] | `BRCLR $40,#$10,$DDF2` | `BRA $DDF2` |
| [`$DEA1`][rdea1] | `LDX #$8189` | `LDX #$5311` |
| [`$DEA8`][rdea8] | `JSR $EBE1` | `JSR $EC08` |
| [`$E16D`][re16d] | `LDX #$800D` | `JMP $E275` |
| [`$E2E8`][re2e8] | `LDAA $8577` | `JMP $E380` |
| [`$E643`][re643] | `LDAA $0221` | `JMP $E662` |
| [`$E67D`][re67d] | `BRSET $3F,#$08,$E69E` | `JMP $E69E` |
| [`$E9D3`][re9d3] | `LDAA $4006` | `LDAA $3066` |
| [`$E9D8`][re9d8] | `STAA $4006` | `STAA $3066` |

**54 register operands and 34 RAM substitutions.** The values are operands or index bases. A single instruction can serve several consumers.

| Earlier → R4 | R4 instruction starts |
|---|---|
| `$1000 → $3000` | `$A02F`, `$A35D`, `$A60B`, `$B3EB`, `$DA89`, `$DAE0`, `$EDB3`, `$EFFB`, `$F0F1`, `$F143` |
| `$100E → $300E` | `$A305`, `$A449`, `$F135` |
| `$1018 → $3018` | `$F140` |
| `$101A → $301A` | `$A30B`, `$A316`, `$A31C`, `$A44C` |
| `$1022 → $3022` | `$A310`, `$F1C2` |
| `$1023 → $3023` | `$A302`, `$A321`, `$F1C7` |
| `$1024 → $3024` | `$F1CD` |
| `$1025 → $3025` | `$F1D2` |
| `$102D → $302D` | `$D646`, `$EDAA`, `$EECD`, `$EF16`, `$EFE3`, `$EFF2` |
| `$102E → $302E` | `$ED6F`, `$EEC5`, `$EED1`, `$EFC8` |
| `$102F → $302F` | `$ED72`, `$EEAC`, `$EEC8`, `$EED4`, `$EFCD` |
| `$1030 → $3030` | `$E8D9` |
| `$1031 → $3031` | `$F005` |
| `$1039 → $3039` | `$A6C5` |
| `$103A → $303A` | `$A2F7`, `$A2FA`, `$A3F0`, `$A3F3`, `$A6F2`, `$B130`, `$E942`, `$E947`, `$F015`, `$F018` |
| `$103F → $303F` | `$A08E` |
| `$040D → $088D` | `$E735` |
| `$0448 → $08C8` | `$A8CE` |
| `$1008 → $0810` | `$F0C7` |
| `$3FD4 → $0832` | `$DC14`, `$F0D9`, `$F105` |
| `$3FD6 → $0834` | `$F0DF`, `$F10D` |
| `$3FD8 → $0836` | `$DBF4`, `$F0E5`, `$F115` |
| `$4000 → $0800` | `$A026`, `$A0AF`, `$B3FD`, `$D63B`, `$EAC4`, `$ED9E`, `$EDDC`, `$EFD8`, `$F0B3` |
| `$4002 → $0802` | `$A11D`, `$F090`, `$F0BD` |
| `$4004 → $0804` | `$EAD8`, `$F05E` |
| `$4007 → $0807` | `$EAF1` |
| `$4008 → $0808` | `$F0E8`, `$F127` |
| `$400C → $080C` | `$F0EB`, `$F11B` |
| `$400E → $080E` | `$DC35`, `$F0EE`, `$F121` |
| `$5000 → $0873` | `$ECFE` |

**75 remaining BANF instruction starts.** Each spans a differing byte and has no corresponding instruction start in the bounded R4 walk. These include overwritten instructions and edits behind bypasses. The addresses below are coordinates in the earlier comparison image. They are not additional active R4 hooks.

| Region | Earlier PCs |
|---|---|
| Reset preamble, mode update and force motor | `$A003`, `$A3C7`, `$A3C9`, `$A3CD`, `$A3CF`, `$A3D1`, `$A3D3`, `$A496`, `$A4AA`, `$A4B2`, `$A4B5`, `$A4BA`, `$A4BF`, `$A56F` |
| Filter, governor, speed and fuel branches | `$A6FC`, `$A6FE`, `$A700`, `$A702`, `$A727`, `$A72A`, `$A776`, `$A778`, `$A77A`, `$A907`, `$A909`, `$A978`, `$A97B`, `$A97D`, `$ACAD`, `$ACB0` |
| Range, base and knock edits | `$B138`, `$B13A`, `$B13C`, `$B13E`, `$B1B7`, `$B1BA`, `$B1BC`, `$B1BE`, `$B63A`, `$B63D` |
| Digital feedback, VSS and transmission paths | `$B849`, `$B94C`, `$B953`, `$B977`, `$B97E`, `$B9BE`, `$B9C5`, `$B9E9`, `$B9F0`, `$BA4D`, `$BA54`, `$BCF6`, `$BCF9`, `$BCFF`, `$CD79` |
| Governor and old board initialization | `$DA85`, `$DAF9`, `$DB29`, `$DB2E`, `$DB33` |
| Idle, knock and cold transitions | `$DC43`, `$DC46`, `$DC94`, `$DC96`, `$DD94`, `$DEC6`, `$E646` |
| Former OC2 handler | `$ED10`, `$ED1F`, `$ED24`, `$ED27`, `$ED3B`, `$ED40`, `$ED45`, `$ED4B` |

</details>

## Comparison notes

**What is known about stock.** The recorded 32 KiB BAMW reference digest is `00b68d760a5a7c610957ae531a124d6f292bc3a8bcf34471ce1eeff03ddff0e8`. No raw image of that identity was available. The target reference is the BMHM image reconstructed by prefixing its `$4000–$FFFF` bytes with `$4000` bytes of `$FF`. Its SHA-256 is `6188975246cf0042979f3a1694e3d43a2985a1452e7547a3b9e8a66d10e65004`.

**Independent cross-check.** The populated `BANF.BIN` has SHA-256 `30e7b0a2079394654c7bdd08e2d3842daca5903e2c6a319a26da93965ca32196`. It is a different 7060 `$D8` release. Aligning its offset zero at CPU `$8000` gives 509 differing bytes from `$A000` through `$FFFF` compared with R4. Of these, 503 land in 261 BANF instruction spans and six in three vector words. This comparison catches changes obscured by transcription errors. It cannot prove the full stock BAMW patch set.

- The [HAC difference list][review] has 309 source rows. Of the 261 control-image instruction starts, 257 also appear there. The four others are `$A003`, `$A449`, `$A44C` and `$E9D3`. All four involve address substitutions.
- The other 52 listing rows do not independently establish custom changes. For example, `$A066` compares with `$28` in R4 and BANF, consistent with the [BAMW factory admission model][admit]. `$A24A` uses `SUBA #$1A` and `$F03E` uses `LDX $02AE` in both binaries despite the text differences. `$BBDD` also has a duplicate source label. These rows stay unassigned pending the exact BAMW image.
- The R4 walk starts with the 21 vector words at `$FFD6–$FFFE` and 16 dispatch slots. It follows both conditional successors and direct calls, and stops at extension targets. It found 5,715 instruction starts, including 1,133 below `$8000`. Conditional reachability, arbitrary indexed calls and execution on hardware are separate questions. The [first-pass archive][status] used a different traversal.
- Selected plain-memory instruction tests checked the mode update, one-time and repeated cleanup, IAC reference limits, counter carry and wrap, snapshot selection, knock thresholding, pending-count transfer and trim reset. All 11,870 additional cases passed. The checks used a temporary instruction interpreter outside this repository. These checks stop at specified exits. They do not model every condition code, interrupt race, bus side effect, actuator or elapsed cycle.

### Identify a saved build

The following comparison includes the entire lower ROM, the production ID, the scheduled and F4 descriptor area, and the upper program plus vectors. No instructions in the bounded R4 walk start in `$8000–$9FFF`. A future patch could place code or pointers elsewhere, so also inspect any new control transfers. Ordinary tune data and the factory checksum are excluded from this comparison.

```python
from hashlib import sha256
from pathlib import Path
import sys

image = Path(sys.argv[1]).read_bytes()
if len(image) != 65536:
    raise ValueError("Expected a 64 KiB 7427 image")
layout = (image[0x4000:0x8000] + image[0x8008:0x8009]
          + image[0x8666:0x876A] + image[0xA000:])
print("Full image", sha256(image).hexdigest())
print("Layout", sha256(layout).hexdigest())
```

| Layout | SHA-256 of the 41,221 selected bytes |
|---|---|
| A | `fb14f91700b6cfce6e4ae3ddf576623820e56da3b22b1906b9674fca7f55ebed` |
| B | `cd54c891a419410622bddc5ceef5e0cc3405568b0ede0facfe46576f5ebcea6b` |
| C | `1591b5d19a53b971f56458c60f040ad9a73c8a8c2e02b9fb5751795d20fe2c8e` |

<details>
<summary>18 distinct port builds · full image SHA-256 values</summary>

| Layout | Filename | Full image SHA-256 |
|---|---|---|
| A | `0.4.3-PWlog-AFR147-BPC142-VE1.bin` | `6729025775eb41d50ed8e46e6266fd8bc16ba42e94ad58ce523b9aa2e63a18a7` |
| A | `CFW-0.4.3-PE40-test.bin` | `e8ed98ae1b1608331e74c7a455f49e098ac5d639b933d4a3a9de67701e9c81a7` |
| A | `CFW-0.4.3-PE40-CL80-test.bin` | `4622813792df7dec4fd7f69a4300436369953c3b21fc150863314a6bc94399b2` |
| A | `0.4.3-v3.bin` | `2abc62b51eac9c4f1833de438e82dd0438c8cd71326f5ecd6c1319ccd5e72c8f` |
| A | `CFW-0.4.3-v3-idle-feedback-spark-test.bin` | `188400e129f58f79b28422bc377d8c91eed23ef7df3b376c8d97832f79d517f4` |
| B | `D8-v3-idle-feedback-wideband.bin` | `53afe392fcdc6097683d94f23d65d2e23e1a0c454ad17a92ddf9d33b5fe4a2b0` |
| B | `D8-v3-idle-async.bin` | `8d5b57291f231bd2b145be61cbd4dacbbdb4748ad60f2558ef8ce28b0a0c8046` |
| B | `D8-v3-idle-async v2.bin` | `6eda9f001acf826e91d3664dc5ac69135c9f239472218650db3a7df89bfbbf96` |
| B | `D8-v3-idle-async-v3.bin` | `715c0b8bed99086863137fcb72b2c509e5661537864492ad58e66bf40a47d4aa` |
| C | `D8-v3-fuel-trim-reset.bin` | `82904bc2e91a0c463d97c0ab8549f0e0895c1dd2cca47a12889664510564a9c8` |
| C | `D8_7427-v4.00_Baseline.bin` | `bc545bfa618d860e7dec9388cc1785a1e9d5326cfc7f9c6c7e7727900dd3ea60` |
| C | `D8_7427-v4.01_BPC-VE-AE-PE.bin` | `b83b5505e6d0fcf7e5f2066a1841e4c05b2711f5540aa174fb739056498ccfaa` |
| C | `D8_7427-v4.02_BPC162-VE-AE-PE.bin`<br>`D8_7427-v4.03_BPC162-EGR-disabled.bin` | `1f4be3b60b60267ce268ac1cd970ef68cea426966fa206ae9cedf80a4ef26f80` |
| C | `D8_7427-v5_BPC162-EGR-disabled.bin` | `4f33fd8e046f5af0cc8bcfad028a3b691833a7e34062bcc303dee60ed0bae9f3` |
| C | `D8_7427-v6_BPC162-EGR-disabled.bin` | `0c72fff5793114d17d71141749ca6e38d0ff7c8363d34f95ad2c9777f0a190cd` |
| C | `D8_7427-V6_R2.bin` | `ac78bd5d2e8d0c19f731cdd39073f0dafea9177b1c6792cd726be5ba3a3e3088` |
| C | `D8_7427-v6_r3.bin` | `a9320f8b74f716549f3484f85a378e8bdb2ddc4504cc263b7e8cb689ad5bf50a` |
| C | `D8_7427-v6_r4.bin` | `c3f29be0f9ef1764c0efa7c4b624a2d3a876ff0277ca7e584c3c19c06760fe15` |

Identical copies of R4 were counted once. Both V3 async-v3 packages contain the same BIN. V4.02 and V4.03 likewise share one digest. All 18 full-image sums over `$8008–$FFFF` agree with the stored checksum at `$8006–$8007`. This additive sum omits the entire lower adapter.

</details>

### Maintaining this record

For a new code change, record the two image digests, the displaced instruction or table entry, the new target, its return or rejoin, its state and interrupt dependencies, and the evidence for the change. Record a tuning edit here only when it switches a code path, redirects a pointer or changes the interpretation of state. Keep pending proposals separate until an image contains them.

### Sources

- [R4 byte archive][asm], [startup trace][start], [version comparison][history] and [cross-ROM transfer inventory][cross] in `7427D8Port` at `ef47e89`.
- [BAMW code listing][hac], [calibration and ALDL layout][aldata], [structural anchors][anchors] and [foreground execution contract][fg] in `7060HWContract` at `c592ebe`.
- [BMHM ROM bytes][bmhm] in `7427HWContract` at `9630eb6`. The [companion hardware reference](D8-7427-Hardware-Map.pdf) and [instruction index](D8-7427-Hardware-Index.html) identify the register writers in more detail.

[asm]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm
[start]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/docs/startup.md
[status]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/STATUS.md
[history]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/research/v6_r4/DIFFERENCE_AUDIT.md
[cross]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/research/v6_r4/cross_rom_transfers.csv
[review]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/research/v6_r4/hac_alignment/difference_review.csv
[hac]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html
[aldata]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_calibration_nowrap.html
[anchors]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/pseudo-source/reference/rom_anchors.py
[fg]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/factory-pseudo-source/reference/foreground_execution_contract.md
[admit]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/factory-pseudo-source/src/startup/factory_admit.c
[bmhm]: https://github.com/snow663/7427HWContract/blob/9630eb650c9d2ff09879dd77c1a9b34c02033c48/maps/structure/bmhm_ownership_rom_evidence.json
[r4000]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1045
[r4043]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1076
[ra0a4]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L3769
[r5000]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2011
[r5400]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2094
[r54af]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2170
[r5483]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2152
[r54f1]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2196
[r42be]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1381
[r42d8]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1399
[r45e0]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1828
[r5a00]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2415
[r54b6]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2174
[r5493]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2159
[r54c1]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2180
[r5600]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2219
[r5620]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2233
[r54dc]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2185
[r56a5]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2293
[r56ee]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2329
[r4472]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1652
[r44cb]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1693
[r4523]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1738
[r4540]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1753
[r5200]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2060
[r5280]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2068
[r52c0]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2072
[r5300]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2076
[r5311]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2077
[r5a2c]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2438
[r5c50]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2606
[r410b]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1194
[r5c00]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2587
[r5c30]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2602
[rd6e3]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L7373
[r6000]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L2667
[r43f0]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1591
[rffe6]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L10067
[rffe8]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L10069
[rfff2]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L10079
[ra000]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L3706
[da000]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L23
[ra023]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L3711
[da023]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L39
[r45aa]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1806
[ra0b2]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L3777
[da0b2]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L99
[r45b1]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1810
[ra124]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L3832
[da124]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L147
[r420e]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1338
[ra331]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L4101
[da331]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L389
[ra360]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L4122
[da360]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L407
[r40a0]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1123
[ra38a]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L4141
[da38a]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L423
[r429a]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1360
[ra3c5]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L4170
[da3c5]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L446
[ra622]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L4375
[da622]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L697
[r40c4]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1147
[raa55]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L4915
[daa55]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L1159
[raa87]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L4939
[daa87]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L1180
[raaa2]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L4952
[daaa2]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L1190
[raabe]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L4962
[daabe]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L1199
[raad1]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L4971
[daad1]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L1207
[raaf2]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L4986
[daaf2]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L1220
[r42f2]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1417
[raafa]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L4989
[daafa]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L1223
[raafd]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L4990
[daafd]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L1224
[rade7]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L5356
[dade7]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L1527
[rb1b5]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L5806
[db1b5]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L1920
[rb3ee]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L6071
[db3ee]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L2144
[r40b2]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1135
[rb604]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L6333
[db604]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L2378
[rb754]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L6490
[db754]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L2527
[r4305]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1432
[rb761]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L6497
[db761]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L2533
[r431f]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1451
[rb767]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L6499
[db767]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L2535
[r4339]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1470
[rb76d]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L6501
[db76d]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L2537
[r4353]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1488
[rb777]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L6505
[db777]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L2541
[r436d]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1507
[rb77d]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L6507
[db77d]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L2543
[r4387]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1525
[rb785]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L6511
[db785]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L2547
[r439c]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1540
[rb7e9]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L6554
[db7e9]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L2583
[r43b6]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1558
[rb823]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L6582
[db823]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L2604
[rd616]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L7281
[dd616]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L5890
[dd6e3]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L5972
[rdaf2]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L7520
[ddaf2]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L6385
[rdaf8]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L7522
[ddaf8]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L6387
[r409b]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1119
[rdbe5]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L7611
[ddbe5]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L6485
[rdc40]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L7652
[ddc40]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L6522
[rdd91]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L7803
[ddd91]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L6649
[rde29]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L7886
[dde29]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L6714
[rdebf]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L7967
[ddebf]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L6776
[rdefc]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L7973
[ddefc]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L6801
[re012]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L7993
[de012]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L6926
[re8a5]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L8688
[de8a5]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L7785
[r4105]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1192
[re8ec]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L8705
[de8ec]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L7815
[r40e2]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1169
[reacd]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L8932
[deacd]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L8033
[r41d4]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1297
[read5]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L8936
[dead5]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L8037
[r4201]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1328
[red6c]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L9260
[ded6c]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L8420
[reda1]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L9287
[deda1]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L8445
[r4197]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1253
[reddf]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L9314
[deddf]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L8467
[r41ac]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1268
[refc5]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L9572
[defc5]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L8684
[refdb]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L9580
[defdb]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L8692
[rf06a]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L9649
[df06a]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L8751
[rf073]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L9652
[df073]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L8754
[rf07f]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L9656
[df07f]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L8758
[rf0a4]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L9678
[df0a4]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L8777
[rf0ba]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L9692
[df0ba]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L8790
[r41c1]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1283
[rf0c4]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L9696
[df0c4]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L8794
[rf0ce]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L9700
[df0ce]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L8798
[r41e7]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1311
[rf0f7]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L9714
[df0f7]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L8813
[r40d3]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L1158
[rf149]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L9745
[df149]: https://github.com/snow663/7060HWContract/blob/c592ebe9af0e67a511b2d5f98c90f56eccfdea56/source/D8/D8_executable_nowrap.html#L8843
[ra409]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L4191
[ra6f9]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L4479
[ra724]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L4500
[ra773]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L4535
[ra904]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L4740
[ra91f]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L4752
[ra974]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L4795
[rab12]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L4999
[rab90]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L5062
[rab93]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L5064
[racaa]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L5193
[rad2e]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L5258
[rad31]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L5260
[rb136]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L5750
[rb20c]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L5841
[rb2de]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L5942
[rb576]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L6274
[rb611]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L6341
[rb637]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L6353
[rb659]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L6370
[rb660]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L6373
[rb6b8]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L6423
[rbb60]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L6721
[rda91]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L7468
[rdaa4]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L7480
[rdae3]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L7512
[rdc91]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L7685
[rdcc9]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L7710
[rdccc]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L7712
[rddc0]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L7824
[rdea1]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L7950
[rdea8]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L7953
[re16d]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L8138
[re2e8]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L8208
[re643]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L8547
[re67d]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L8561
[re9d3]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L8809
[re9d8]: https://github.com/snow663/7427D8Port/blob/ef47e89f595e8a363aeeaa72d209a4f552edf681/disassembly/v6_r4/D8_7427-v6_r4.asm#L8811
