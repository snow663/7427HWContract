# OS 16263425 · SCI and queued SPI

**SCI is initialized with both directions disabled.** The application changes the divider from the value in the boot table. Both paths write zero to SCCR1. No direct SCI byte service was found in the [reference donor](reference.json). The neighboring interrupt services queued SPI (QSPI). The [J1850 path on vector 25](vpw.md) uses another address range.

These are static traces. The register names follow the [MC68332 user manual](https://www.nxp.com/docs/en/user-guide/MC68332UM.pdf), §§6.2–6.4 and Appendix D.4, as a comparison model. They do not identify the exact silicon in service number 16250279. File PCs are hexadecimal. An absolute short operand such as `$FC08.W` sign-extends to `$FFFFFC08`. [qsm_init.csv](qsm_init.csv) shows the low 24 bits to compare with the boot pointer `$00FFFC00`. Equality of physical decoding is conditional on the hardware.

The [QSPI transaction inventory](qspi_inventory.md) extends this static trace with the actual queue templates, 809 modeled transfer completions, and observed RAM consumers.

## Two ways to initialize the same register range

| Operation | Boot routine | Application |
|---|---|---|
| Entry | Direct calls at `$000900`, `$000A08`, `$001A9A`, `$002024` to `$0016DC` | [Application entry](startup.md) calls `$042542` at `$020852`. The path reaching `$042652` calls `$063104` |
| Access | `$0016F6` loads A2 through `[$002460]`. A3 points to `$0023E8`. D3 starts at 15. `$001704 / 06` copies 16 words using postincrement and DBRA | Eight absolute moves at `$063104–$06313C`. RTS at `$063144` |
| QILR / QIVR | `[$0023EC] = $0040` in one word | `$06310C / 14` write bytes `$08 / $40` from `$023B78 / 79` |
| SCCR0, divisor | `[$0023F0] = $0040` (64) | `$063134` writes `[$023B7E] = $0053` (83) |
| SCCR1, enable and framing | `[$0023F2] = $0000` | `$06313C` writes `[$023B80] = $0000` |
| SCSR / SCDR | Copy attempts zero writes at offsets `+$0C / +$0E` | No direct status or data access found |

These are separate execution paths. The boot copy does not have to precede every application entry. The CSV records attempted writes, including reserved and status locations, without assuming they all latch. The control word clears TE, RE and the SCI interrupt enables. Under the comparison model the potential rate is system clock divided by `32 × SCBR`. The two divisors imply denominators 2048 and 2656. Neither a running baud nor a connector pin follows from those constants. With TE clear, PORTQS bit 7 low and DDRQS bit 7 set are consistent with GPIO output in this model.

## Why the active interrupt belongs to QSPI

QILR `$08` gives QSPI level 1 and SCI level 0. With QIVR `$40`, hardware supplies the low vector bit, zero for SCI and one for QSPI. These are numbered vectors. The level 1 autovector at decimal slot 25 is independent.

| Source under this model | Decimal slot | Boot target | Application entry at VBR + offset | Behavior |
|---|---:|---|---|---|
| SCI | 64 | `$000A50` | `$040100 → $056C2E` | Default RESET instruction, then JMP `$020800` |
| QSPI | 65 | `$000A50` | `$040104 → $056BB6` | A0 loaded with `$05EB86` at `$056BC0`, shared JSR (A0) at `$056C00` |

Before the interrupt, the two submission helpers `$063B3E` and `$063B76` test `$ACE0` with interrupts masked. If it is zero, they install the descriptor and call `$05EC0E` at `$063B58` or `$063B90`. Otherwise they pass the descriptor to `$063E14` or `$063FC4` with the same queue object at `$FFACCC`. The [call index](serial_calls.csv) lists 41 and 2 direct callers of the two submission helpers.

1. At `$05EB8A / 90`, clear bit 7 in `$FC1A` and `$FC1F` (SPE and SPIF). A4 loads the current descriptor from `$ACE0`. A1 loads its configuration pointer at +12. A zero destination at +8 skips the receive copy.
2. Configuration byte +8 selects receive RAM at `$FFFD00` or `$FFFD02`. Byte +9 selects a copy of low bytes (`$066294`) or whole words (`$0662B6`). Both entries land on DBRA before their first move. Descriptor byte +22 gives the count, including a zero-count skip.
3. The completion path calls `$063CC6` with the address of descriptor +16 and clears `$ACE0`. If signed word `$ACD8` is positive, `$063CFE` supplies the next descriptor, stored at `$05EBFE`. `$05EC02` calls `$05EC0E` to restart.
4. The restart can copy 16 transmit words to `$FD20` and eight command words to `$FD40`. It configures `$FC18 / 1E / 1C / 1A` and sets SPE at `$05EC88`. QSPI RAM and control use explain this callback independently of the vector model.

## Search limits and reproduction

An aligned full-file search for `$FC08–$FC0F` yields three hits. `$06313A` and `$063142` are the destinations above. `$0240EC` is the signed displacement of BNE.W at `$0240EA` to `$023CF4`. No even-aligned word contains `$FC0C–$FC0F`, including low-byte aliases. Among aligned 32-bit constants for the range `$00FFFC00–0F` or `$FFFFFC00–0F`, the sole hit is the base at `$002460`. Its direct long reference leads to the boot copy. This search cannot exclude computed addresses, aliases, RAM code or code outside the donor.

Run `python3 blackbox/serial_trace.py "$BLACKBOX_BIN"` to check the donor and reports. Use the [folder tests](README.md#reproduce) to check snapshots without a BIN. The public files contain derived observations only. No baud, pin routing or firmware has been changed.
