# GM OS 16263425 · disassembly

**[Open the symbol index](index.md)** to jump straight to a routine. For a continuous read, start at [reset](listing/000000.lst#L7), follow the [application entry](listing/020000.lst#L11), then open the [scheduler](listing/060000.lst#L2688). The [task table](tasks.csv) identifies the ten workers created during startup.

This disassembly covers the normal boot, scheduled work and selected interrupt and I/O paths of the [512 KiB donor](../reference.json). The address column is a byte offset in the zero-based, big-endian file. The listings are annotated disassembly. They omit binary data and cannot be assembled into a replacement image. The physical 16250279 has yet to be matched to this OS.

## Transfer review

[Read the nine non-indexed transfers](boundaries.lst) flagged by the wider static walk. The jump at `$065DDA` re-enters `$0009FA`. Four vector stubs supply A0 at `$056C00`. The call at `$002016` depends on RAM. Six absolute calls leave the file, five under a shared presence test and one under a separate signature check. These excerpts supplement the two-pass replay listings. Their **R** and **S** markings and line numbers remain unchanged.

## Second pass

**7,410 additional instructions** bring the listing to 50,709 instructions and 198 named symbols. All prior instruction addresses, widths and replay classifications are preserved. The new instructions come from static analysis. The emulator still starts at reset and runs 512 rounds with no tester input.

- [Follow four input bits through the scheduler](inputs.md). The first stable sample, decoded value and report appear in different rounds. Isolated tests cover all 256 changes between stable patterns.
- [Follow 48 indexed jumps](switches.md). The selector tables contain 332 slots and 292 distinct destinations. The replay took 27 distinct slots at 17 sites in 1,835 visits.
- [Find the 62 additional routines](frames.csv) with a direct caller, checked register saves and a single return. These contribute 5,108 instructions. Another 2,302 instructions follow from switch cases in code previously listed.
- [Trace interpolation calls](#calibration-grid-helpers). The 57 call sites include paths where the same helper receives different grid addresses.

## Reading a listing

In the [four-tick job](listing/058000.lst#L1069) the line `058F50 R  6  jsr  message_service` marks a six-byte call at `$058F50`. **R** means the emulator reached the instruction during this run. **S** means a reviewed entry or branch led to it statically. A branch instruction marked R says nothing by itself about which arm ran.

| Name or file | How to use it |
|---|---|
| [symbols.csv](symbols.csv) | Reviewed names and short descriptions. Includes the 28 existing names from the serial analysis. A block is a point within a routine. An interface is catalogued without its body. |
| [entries.csv](entries.csv) | Address, label, first observed round, incoming call count and listing line. `sub_` identifies a decoded call destination whose function is still unknown. `ext_` is outside the current listing and may still be in this image. |
| [calls.csv](calls.csv) | One row per call site and destination. The shared IRQ call at `$056C00` reached two different callbacks in this run. This accounts for 1,571 rows from 1,570 instructions. The [vector analysis](../startup.md) establishes two more possible callbacks. |
| [jumps.csv](jumps.csv) | One row per distinct computed jump edge or unresolved site. `evidence` describes the site, `edge` records whether this transfer ran, and `body` describes the target. A known target can be reached by another path. |
| [cases.csv](cases.csv) | Selector, encoded base, actual slot address, target label, quiet visits and first round. `loc_` is a local destination without a semantic name. |
| [frames.csv](frames.csv) | Direct call witness, register saves, spill, address of the RTS instruction, covered bytes and local switch count. |
| [grids.csv](grids.csv) | Call and address source, possible or observed base, stride and the range of observed fixed-point inputs. |
| [tables.csv](tables.csv) | CPU32 table lookup and interpolation sites. The segment column is populated only for fixed long addresses inside a directory span. A table's dimensions, units and physical meaning need separate evidence. |
| [spans.csv](spans.csv) | Complete file partition with inclusive endpoints. An unclassified byte can still belong to code or data. No free space is inferred. |
| [coverage.json](coverage.json) | Counts and donor identity for this revision. |

## Verified scheduler behavior

The [task constructor](listing/064000.lst#L945) publishes the saved stack at offset 4 of each task object. The initial ten bytes contain a word of 1, a zero longword for A6 and the entry PC. All ten published frames matched those values. The ten stack allocations are disjoint. The list insertion routine sorts on byte 9, highest value first.

Seven tasks have repeat intervals. The other three are the [receive worker](listing/064000.lst#L1973), a descriptor worker and a worker waiting on the event at `$FF99B4`. The table counts visits to the first job after each periodic wait. All seven measured intervals matched the values passed to [arm_periodic_task](listing/060000.lst#L1159).

| Interval in ticks | Task entry | Wait object | First job | First round | Job visits |
|---:|---|---|---|---:|---:|
| 1 | `$06602E` | `$FFA0B0` | `$0539FA` | 0 | 513 |
| 2 | `$0662BC` | `$FFA0B6` | `$04825E` | 1 | 256 |
| 4 | `$0662C4` | `$FFA0BC` | `$058ECC` | 3 | 128 |
| 8 | `$066314` | `$FFA0C2` | `$05E470` | 7 | 64 |
| 16 | `$0662A4` | `$FFA0C8` | `$037800` | 15 | 32 |
| 80 | `$0662FC` | `$FFA0CE` | `$05F0CE` | 79 | 6 |
| 160 | `$0662CC` | `$FFA0D4` | `$05C962` | 159 | 3 |

Round 0 includes the direct startup call to the channel 7 callback. That explains the extra visit to the one-tick job. There are 512 subsequent timer rounds. These intervals are measured in model ticks. Wall-clock timing is unknown.

**Why the transmitter ran on rounds 3 and 7.** The [task entry](listing/064000.lst#L2291) starts a [wait loop](listing/064000.lst#L1753). Its job at `$058ECC` calls [message_service](listing/064000.lst#L2038), whose middle call is [schedule_tx](listing/058000.lst#L18). The job and transmit scheduler ran on exactly the same 128 rounds. The no-request run emitted one background frame at round 7.

**A second segment directory.** The [boot check](listing/000000.lst#L292) uses the start and inclusive end at `$02000C`. The [application check](listing/05C000.lst#L2361) uses start and byte length at `$0230B8`. All seven actual calls to the [word sum loop](listing/064000.lst#L408) occurred in round 79. The [side-by-side check](segment_checks.csv) matches each range exactly, including the last two entries in order 7 then 6. The application check routine was called again on later 80-tick rounds, but the seven sums ran only once.

## Calibration grid helpers

The [call map](grids.csv) has 66 source paths across 57 calls. Of those calls, 25 executed with 23 distinct base addresses during the replay. Three routines implement two-dimensional interpolation.

| Entry | Element type | Call sites | Observed calls |
|---|---|---:|---:|
| [`$065300`](listing/064000.lst#L1230) | Signed word | 8 | 554 |
| [`$06536C`](listing/064000.lst#L1263) | Unsigned word | 27 | 1,090 |
| [`$065588`](listing/064000.lst#L1428) | Unsigned byte | 22 | 1,600 |

A0 points to the first row. D2.W gives its stride in bytes. D0.W is the horizontal coordinate, D1.W the vertical coordinate. Each high byte selects an integer index and each low byte supplies a fraction in steps of 1/256. The code advances A0 by the integer row index times the stride, then blends adjacent elements in two rows. The row results retain eight fractional bits. A register-pair lookup blends the rows. The final add and shift round the result into D0.

[grids.py](../grids.py) recomputes each return from the original image with integer arithmetic independent of the emulator's line-F handler. All 3,244 returned low words matched. This checks the model against the reconstructed expression. Physical CPU rounding still needs separate confirmation.

The three calls at [`$055420`](listing/054000.lst#L781), [`$05EA1C`](listing/05C000.lst#L2669) and [`$0618E6`](listing/060000.lst#L1314) used the **same base `$00FBA0`** and 34-byte stride. Each ran 64 times. Their results go to `$A6C6`, `$A6C0` and `$A6C4` respectively. At [`$025A66`](listing/024000.lst#L329), the two possible bases are `$00CB5A` and `$00CA1A`. Only the first reached the call in this run.

The source search follows local predecessors back to an A0 load or the start of a path. `absolute` identifies a fixed LEA operand. Two `indexed` loads have no observed address. One [incoming pointer](listing/060000.lst#L1994) was observed at `$0131BE`. Coordinate ranges in the CSV are raw unsigned words. Strides do not establish the number of rows, physical units or complete allocation bounds. At [`$02C4CA`](listing/02C000.lst#L452), a horizontal value of 3584 selects column 14 of a 15-word stride. The fractional weight on the next element is zero there.

## Coverage and limits

| Classification | Instructions | Bytes |
|---|---:|---:|
| Reached in this replay | 18,290 | 67,386 |
| Additional static paths | 32,419 | 117,346 |
| Mapped structures and jump tables | | 3,554 |
| Unclassified | | 336,002 |
| Whole file | 50,709 decoded | 524,288 |

The 19 listings group instruction starts by 16 KiB address windows. Instructions may straddle a window boundary. Direct branches retain symbolic targets. A call operand alone does not establish that a routine body is present. The traversal follows conditional branches and fall-throughs from observed PCs and selected routine entries. For [reviewed indexed jumps](../switches.py), the walker checks the register, index width, scale, base, load and jump before following the listed destinations. The 332 table slots occupy 1,328 bytes counted as data. Most upper bounds are inferred from table layout. All 18,290 observed starts decoded without overlap. Where a next PC was directly predictable, the emulator's next PC had to agree.

The [direct-call checks](../frames.py) begin at a specific JSR and require every decoded path to stay in the local body up to the sole RTS, treating calls as returning. The decoder checks the contiguous instruction span and matches register saves to restores. Four routines also spill a pointer to a local released by UNLK. The [five checks](listing/064000.lst#L1178) called from the 16-tick job illustrate why the distinction matters. The replay visits their common test and skips all five calls.

The project tracks 658 listed entry points and 138 entries outside this pass. Of 52 computed jump sites, 48 have reviewed tables, one additional site has a recorded target and three remain unresolved. Static decoding does not prove reachability or rule out alternate entry points. Flash authorization and programming internals are outside this pass. Raw firmware, vehicle-specific data, and external hardware behavior are outside the listings.

## Rebuild and maintain

The donor matches PCM Hammer's [BlackBox test image](https://github.com/PcmHammer/PcmHammer/tree/b5adf9e243e32f3ab9c433c88c4204cbc23e0e70/Apps/Tests/TestData). [disassemble.py](../disassemble.py) checks the full SHA-256 before starting the CPU. It runs the existing [peripheral model](../reset.md#hardware-model) without a tester request. The per-interrupt instruction allowance rises to 750,000 to let the round 79 sum loop finish. The ROM, registers and device events use the same model as the original reset test.

From the repository root with Python 3.9 or newer, use the standard library to check the saved listings. For the live rebuild use the two pinned packages and a private copy of the donor.

```sh
python3 -m unittest discover -s blackbox -v
python3 -m pip install capstone==5.0.7 unicorn==2.1.4
export BLACKBOX_BIN=blackbox/private/BlackBox_512KiB_16263425.bin
python3 blackbox/disassemble.py "$BLACKBOX_BIN"
python3 -m unittest discover -s blackbox -v
```

Edit [symbols.csv](symbols.csv) to maintain names. Preserve verified names used by [serial_trace.py](../serial_trace.py). The generator checks all outputs by default. Use `--emit` with a new directory to review a revised listing alongside the previous one. The generated index and switch report recalculate the line links. Check the hand-written guides when listing lengths change.

The decoder uses Capstone's 68020 instruction forms with a CPU32-specific decoder for signed and unsigned table instructions. See the [Motorola programmer's reference](https://www.nxp.com/docs/en/reference-manual/M68000PRM.pdf), CPU32 instruction section, for the register-pair and memory forms. The implementation rejects unsupported line F encodings. The exact derivative on the photographed board remains unresolved.
