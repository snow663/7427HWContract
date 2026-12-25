# Hardware, scheduling and transmission

[Overview](README.md) · [Engine and ALDL](engine.md) · [BDWM source](source/%240D_HACK.SRC) · [BJKZ source](../0E/source/BJKZ_HAC.src) · [BMHM factory instructions](../maps/structure/factory_global_instructions.csv)

All addresses are HC11 CPU addresses. The dollar sign means hexadecimal. Each row refers to BDWM `$0D`, BJKZ `$0E` and factory BMHM `$31`, in that order. The two HAC files show what the disassembler printed. Only the BMHM column is backed by a complete image.

## Startup and board interface

All three load X with `$1000`, load A with `$03`, store it at `$3D,X` (INIT at `$103D`) and reload X with `$3000`. The first 13 bytes of BMHM startup and the 69-byte register routine through RTS have matching normalized instructions in both listings. Chip-select setup writes `AC CB 00` at `$305D / $305F / $305E`, then `90 FF 00` at `$3061 / $3063 / $3065`.

| Entry or operation | BDWM | BJKZ | BMHM |
| --- | --- | --- | --- |
| Reset vector `$FFFE` and startup | `$F8D3 → $7200` | `$FCBB → $7200` | `$FC29 → $7100` |
| INIT store | `$7208` | `$7208` | `$7108` |
| Register routine | `$CA8A` | `$CD71` | `$CC7C` |
| TBI `$B93A` or CPI/PFI `$B91A` → `$3FFC` | `$723A` | `$723A` | `$713A` |
| REF IRQ `$FFF2` | `$7597` | `$75EA` | `$74EA` |
| Main timer TOC3 `$FFE4` | `$79EA` | `$7A3D` | `$793D` |
| Knock TOC1 `$FFE8` | `$CC8A` | `$CF71` | `$CE7C` |
| Serial SCI `$FFD6` | `$F494` | `$F87C` | `$F7EA` |
| Force motor store to `$3068` | `$7AD9` | `$7CA3` | `$7BA3` |
| TCC store to `$306A` | `$C3A2` | `$C660` | `$C56B` |

**Same port, different initial state.** The startup calls at `$74FE / $750F / $740F` enter `$755E / $75D3 / $74D3`. With the listed option bytes, BDWM initializes `$306C` with `$5100`, writes `$DFFF` to `$3FCC` and `$D000` to `$3FEA`, then seeds the gear index `$D3` with 2. The other two start that routine by writing `$D000` to `$3FCC`, write `$DFFF` to `$3FEA` and seed `$D9` with 1. These are software commands. Vehicle gear and electrical polarity require the rest of the system.

### Which hardware references differ

[hardware.csv](hardware.csv) compares literal memory operands in `$3000–3FFF`. Across 57 distinct starting addresses, 54 have the same counts by mnemonic. The three exceptions explain why a port inventory alone cannot establish equivalent behavior.

| Address | Explicit sites in BDWM / BJKZ / BMHM | Interpretation |
| --- | --- | --- |
| `$3027` | 0 / 2 / 2 | BJKZ and BMHM read it twice around the transmission input capture. |
| `$306C` | 6 / 4 / 4 | BDWM adds `$756F` and `$C3B6`. All three also have other writes here. |
| `$3066` | 0 / 0 / 2 | Likely a disassembly boundary error in both listings. See below. |

BDWM calls `$F081` from `$7B6A` and `$F73E`. BJKZ calls `$F476`. Both listings start decoding one byte early at `$F080 / $F475`. The printed instructions can be encoded as `8B B6 30 66 88 80 B7 30 66 39`. Starting at the target instead gives `LDAA $3066`, `EORA #$80`, `STAA $3066` and `RTS`. These nine bytes match BMHM `$F3E4–F3EC`. This is an inference and the CSV retains the literal counts.

The scan covers printed instructions in `$7200–F8EE` and `$7200–FCD6` and the rooted BMHM inventory. It excludes immediate addresses, indexed addressing, vector words and ALDL selectors. Each word access counts once at its starting address. Identical counts cannot establish ordering, values, reachability or pin function. The [earlier two-way hardware map](../0E/hardware-sites.csv) also covers indexed sites and uses a different denominator.

## What happens on a scheduler tick

The TOC3 paths advance the compare and acknowledge the flag. All three select one of sixteen segments using the low nibble of `$0002`. They differ in how they handle the stack, an unfinished tick and the return to idle.

| Stage | BDWM | BJKZ / BMHM |
| --- | --- | --- |
| Entry to normal work | `$7A05–7A20` records overrun state, tests the TSX result against `$03F7`, sets `$3A` bit 3 on mismatch and reloads SP with `$03FF`. | `$7A58–7A7A / $7958–797A` checks a lower bound of `$03B0` with upper bound `$03F7` or `$03EE` according to overrun state. Recovery clears `$4F` bit 2 and loads SP with `$03F6`. |
| Overrun and fixed work | `$7A09–7A14` can save the segment in `$03` and set `$3A` bit 5. Fixed work including the `$3068` store is inline. | Calls `$7C6D / $7B6D` before the `$4F` bit 2 test. An overrun can return by RTI at `$7A88 / $7988`. |
| Segment selection | `$7B7C–7B87` indexes the word table at `$7BEA`. | `$7B44–7B4F / $7A44–7A4F` index `$7B85 / $7A85`. |
| Completion | Clears the busy bit at `$7B89`, refreshes RAM via `$02BE` at `$7BA9–7BE4`, then reaches CLI / WAI at `$7BE6`. | `$7B79–7B84 / $7A79–7A84` either re-enter the tick body or use RTI. A separate foreground path at `$756C / $746C` gates RAM refresh with `$51` bit 2, uses `$029A / $029B` and checks stack use before WAI. |

The BDWM listing prints the `$7BEA` dispatch data as instructions. The indexed load and indirect call establish the table use. A complete list of segment destinations and exact interrupt latency would need the matching ROM.

## Why the transmission code differs

### Speed input

BDWM `$AF5C–AF61` saves a ratio at `$F3`. At `$B07F–B09B` the code combines that ratio and transmission output speed `$CB` via `$F23F`, shifts with overflow handling, and stores the result in `$B7` and `$BE`. A separate capture sequence follows at `$B09D`. It selects `$3FE0 / $3FC2` or `$3FC6 / $3FF8` using `$5D02` bit 4. BDWM still acquires speed data.

BJKZ `$B069–B0A2` and BMHM `$AF74–AFAD` take an additional input-speed measurement. They read `$3027` before and after the capture word at `$10,X` with X = `$3000`, re-read the capture if the count changed, then use `$5D11 / $5D12` for the input pulse conversion. The path also checks gear against 3 and can divide using `$5D15`. That input-capture sequence is absent at the corresponding point in BDWM.

### Shift solenoid selection

The three paths clear the low two bits of the `$004C` shadow with `ANDB #$FC`, combine the indexed table value using `ABA` and store it back. The patterns are different for every index. These are the encoded low bits before subsequent board handling.

| Version | Routine and index | Table | Index 0 | Index 1 | Index 2 | Index 3 |
| --- | --- | --- | --- | --- | --- | --- |
| BDWM | `$C32A–C338`, `$D3` | `$B3A1` | `03` | `02` | `00` | `01` |
| BJKZ | `$C609–C617`, `$D9` | `$B40E` | `01` | `00` | `02` | `03` |
| BMHM | `$C514–C522`, `$D9` | `$B319` | `01` | `00` | `02` | `03` |

BJKZ prints `FCB #00` for its second entry. BMHM contains a literal zero. BDWM's output call at `$7C8C` is gated by `$400F & $C0`, clear in this tune.

### The dedicated 3–2 PWM command

1. BDWM `$755E–756F` clears `$012E`, loads `$012F` with `$51` and writes the initial word to `$306C`.
2. `$7C0E` calls `$CD23`. The routine advances a saturating timer at `$0130`. It handles a commanded override from `$0118` and tests shift flags at `$007F`. The active interval compares the timer with `$5E8E`, raw 40.
3. `$CD98–CDDF` can select `$5E8C / $5E8D` overrides or look up base duty via `$5E90`. Flags at `$5E89` select temperature and A/C compensation. The clamp at `$CE29–CE39` uses `$5E8A / $5E8B`, raw 0 and 230. Some override and inactive paths return earlier.
4. After the TCC command at `$C3A2`, `$C3A5–C3B9` checks `$400F` bit 0 and `$400E` bit 2. With both clear, it loads B from `$012E` and A from `$012F` and stores D at `$306C`. The transmission stream at `$5447` identifies `$012E` as 3–2 PWM duty.

BJKZ and BMHM return at `$C663 / $C56E` immediately after the TCC write. Their `$5E89` falls **inside** the 17 × 6 upshift/downshift speed table starting at `$5E3A` in the [paired definitions](../0E/xdf-crosswalk.csv). Transplanting BDWM's 3–2 calibration at its original address would change shift speeds in those versions.

## Learned shift pressure

| Quantity | BDWM | BJKZ | BMHM |
| --- | --- | --- | --- |
| Startup test | `$733F–7357` | `$733F–7368` | `$723F–7268` |
| Retained range including check byte | `$031B–0327` | `$02F7–032A` | `$02F8–032B` |
| Count | 13 | 52 | 52 |
| If the eight-bit sum is nonzero | Fill with `$00` | Fill with `$80` | Fill with `$80` |
| If the entire range is zero | Accept | Refill | Refill |

BDWM `$B755 / $B757 / $B759` point at `$031B / $031F / $0323`. `$BB23–BB33` selects an index from 0 to 3 by three throttle comparisons. `$B6D0–B6D7` adds the index to the cell base. The diagnostic words at `$5511–5527` also enumerate twelve locations. The check byte is the thirteenth byte, `$0327`.

At `$B73D–B74D` the regular learned write computes `check + old − new` modulo 256, then stores the cell and check together with interrupts masked. The other two use the same arithmetic for ordinary writes. BJKZ's two bulk replacement paths print the opposite correction from BMHM. See the [specific paths and numeric example](../0E/code-differences.md#learned-shift-values-and-checksum).

Two BDWM transcription issues deserve a ROM check. The pointer row printed as `B76A LB76B` conflicts with its preceding address. The indexed offset `$B755 + $16` and the label both indicate `$B76B`. The Mode 4 clear at `$F37E–F396` repeats the stores to `$0323 / $0325`. Its printed instructions do not show a direct clear of `$0327`. Do not infer a field failure from these lines.

## Torque reduction and spark

- **BDWM** subtracts `$022E` and then `$0154` at `$A8D7–A8E1`. It tests `$0154` again at `$ABA2` and loads the single `$414B` torque retard limit if nonzero. No direct writer to `$0154` was identified in this listing. Its use establishes a consumer, while the conditions that supply a nonzero request remain unresolved. `$015A` serves the code 15 timer at `$E54D / $E572`.
- **BJKZ and BMHM** have an extra `$A4 & $0F` gate at `$A908 / $A808` before the low-octane subtraction. When active they subtract `$55F2`. This byte is zero in factory BMHM. They both subtract `$015A` at `$A916 / $A816`. BJKZ uses the single `$414A` torque limit.
- **BMHM** adds a qualified state, countdown `$015E`, scaled request at `$DAA8–DADA` and a second limit at `$414C` selected through `$AAE4–AAEE`. [The two-way trace](../0E/code-differences.md) details which bits choose each path. Counts alone do not establish elapsed time.

## How to use the address comparison

The `SPANS` list in [compare.py](compare.py) pairs fourteen ranges by repeated instruction sequences and checked anchors. Each entry gives the first and last BDWM **instruction starts** and the first BMHM PC. For a BMHM instruction inside a range, add the difference between its PC and the first BMHM PC to the first BDWM PC. BJKZ uses the [six two-way ranges](../0E/code-differences.md#program-addresses). For example, `$7FAA` maps to `$808D / $80AA`. The offsets change after insertions. The large transmission blocks are deliberately outside this translation.

Of 14,523 BMHM instruction starts, 9,870 fall within these ranges. All three print matching mnemonics and normalized operands at 4,544. Another 2,945 have a changed control target that maps to the corresponding address. The other 2,381 rows include memory relocations, immediate constants and pointers, targets outside the checked ranges, missing labels and unusual syntax. An operand change needs review before classifying it as a behavior change.

These ranges were selected for alignment. The numbers describe **coverage**, with no estimate of whole-program similarity. The comparison preserves immediate markers, masks and X/Y indexing, but cannot recover direct versus extended encoding from every printed operand. A CPU address passed in a register can refer to a different variable in each image.
