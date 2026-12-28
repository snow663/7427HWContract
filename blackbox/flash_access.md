# OS 16263425 · flash bus access and programming voltage

The factory application **enables the write-cycle chip select**, although the
reset entry disables it. The separate PCM Hammer Black Box RAM kernel owns the
explicit Intel program/erase voltage and command sequence in its public source.
These are different controls: an addressable write cycle does not by itself
program the nonvolatile cells.

This is a donor-specific CPU-side comparison, not a verified schematic. The
physical 16250279 has not yet been read or matched to this OS. The MC68332 SIM
register layout is a comparison model; the exact GM-marked controller variant,
external wiring and voltages remain unverified.

## Factory chip-select initialization

The reset entry writes six immediate words at `0x000800–0x00081E`.
The application reaches `0x020852 → 0x042542 → 0x04FF5C` and loads the
SIM configuration from ROM. [flash_accesses.csv](flash_accesses.csv) records
each selected write's PC, operand width, source and value. Absolute short
operands sign-extend on the CPU; bus addresses are shown with their low 24 bits.

| SIM register (bus address) | Reset | Application PC, ROM source | Application |
|---|---:|---|---:|
| CSPAR0 (`FFFA44`) | `0ACF` | `04FFE4 ← 0232B2` | `0ACF` |
| CSPAR1 (`FFFA46`) | `00A2` | `04FFEC ← 0232B6` | `00EE` |
| CSBARBT (`FFFA48`) | `0006` | `04FFD4 ← 0232B8` | `0006` |
| CSORBT (`FFFA4A`) | `6820` | `04FFDC ← 0232BC` | `6860` |
| CSBAR0 (`FFFA4C`) | `0006` | `04FFF4 ← 0232BE` | `0006` |
| CSOR0 (`FFFA4E`) | `1060` | `04FFFC ← 0232C0` | `7060` |

At `0x050094` the application compares the longword at `0x094000`
with `0x4145442A`. Equality keeps the values above. Otherwise the next two
writes load CSORBT = `6820` at `0x0500A0` and CSPAR1 = `00A2`
at `0x0500A8`. The existing quiet-boot model has no such signature and
observes the fallback. The branch does **not** change CSOR0.

The Motorola [MC68332 manual](https://www.nxp.com/docs/en/user-guide/MC68332UM.pdf)
§4.8 and appendix D give the following interpretations. The base register
block-size field 6 selects 512 KiB beginning at address zero. CSPAR0's two
low pin-assignment fields select the 16-bit functions CSBOOT and CS0.
The option words decode as:

| CSOR value | Byte lanes | Access | Wait states | Space |
|---|---|---|---:|---|
| `6820` | both | read | 0 | supervisor |
| `6860` | both | read | 1 | supervisor |
| `1060` | disabled | write field, no lane enabled | 1 | supervisor |
| `7060` | both | write | 1 | supervisor |

Thus normal application configuration allows supervisor writes within
`0x000000–0x07FFFF` through CS0 under this SIM interpretation. CSBOOT covers
the read cycles. These may generate separate external control strobes;
the actual CE#, OE# and WE# connections must be traced on the board.

## Factory Port F and the RAM shadow

At the boot callback `0x0020A6` (pointer at `0x00041C`), the operand
`0x00236E` supplies `88` to PORTF0. The callback's invocation is not
established in the quiet boot. Application initialization is explicit:

| PC | ROM source | Destination | Byte value |
|---|---|---|---:|
| `04FFAC` | `023290` | PORTF0 (`FFFA19`) | `28` |
| `04FFB4` | `0232AE` | DDRF (`FFFA1D`) | `F8` |
| `04FFBC` | `0232AF` | PFPAR (`FFFA1F`) | `02` |
| `042580` | `023290` | RAM shadow (`FF9D61`) | `28` |

The shadow initialization is reached on the branch where the low byte of D0
from `0x051C90` is zero. Under the SIM model, PF4 is a GPIO output driven
low by both initial PORTF0 constants. The later literal-address write sites
derive from the same RAM byte:

| PORTF0 write PC | Shadow action | Surrounding code / caller |
|---|---|---|
| `02B3AC` | set bit 7 | descriptor worker `02B372` dispatches via `023346`, selector 0 points to `02B3A2` |
| `042646` | set bit 6 | initialization `042640` ORs `40` into the shadow |
| `047D92` | set bit 7 | helper `047D7E` called at `042670`, also configures QSPI |
| `04E4DC`, `04E4EE` | clear then set bit 5 | routine `04E418` uses complement of `20`, then ORs `20` |
| `04E522`, `04E534` | clear then set bit 5 | second path in `04E418`, after a time comparison |
| `05F354` | set or clear bit 3 | routine `05F2DC` tests `FFB470`; caller `03781A` |

The PF5 routine is called at `0x0426D2` during initialization and
`0x04827A` from the two-tick job `0x04825E`. Its two pulse paths first
test `FF9D51` and `FF9D5A`; the second also tests `FF8804` and compares
`FF9D6C` against `FF9D56`. Both use argument 5 with the short delay
routine `0x06619E`. The PF3 routine runs within the 16-tick job
`0x037800`. These are modeled tick intervals, not calibrated time.
The read at `0x04961C` tests bit 3 of the shadow rather than writing it.

Cross-check: the [existing atlas](disassembly/README.md) records the
application initialization writes as observed, the PF5 pulse paths as static
(`S`), and the PF3 routine as observed in its quiet run. The descriptor
worker entry and its dispatch are observed, but selector 0's branch lies
outside that observed listing. The boot callback and descriptor selector 0
are retained as separately checked static evidence, not added to the atlas's
admitted or executed coverage.

No listed operation explicitly sets bit 4; the shadow operations preserve
it. This is **not** a proof of the absence of all computed or indirect
register writes, of every possible resident programming path, or of the
physical voltage. The verifier examines aligned occurrences of the literal
register operands, adjacent byte lanes and the two conventional long-address
aliases. It distinguishes a branch displacement at `0x02498E` and the
literal low-flash table address `0x0000FA4A` at `0x03E2E0` from SIM
register accesses. There are ten aligned direct PORTF0 writes (including
the two constant writes). The two constant values do not assert PF4.

## Independent PCM Hammer programming kernel

Source reviewed at PCM Hammer develop commit
[`b5adf9e243e32f3ab9c433c88c4204cbc23e0e70`](https://github.com/PcmHammer/PcmHammer/commit/b5adf9e243e32f3ab9c433c88c4204cbc23e0e70).
The [Black Box build](https://github.com/PcmHammer/PcmHammer/blob/b5adf9e243e32f3ab9c433c88c4204cbc23e0e70/Kernels/68k-VPW-Asm/BuildKernel.cmd#L23)
selects the 68332 target and RAM execution address `0xFFC300`.
The [Black Box-specific definitions](https://github.com/PcmHammer/PcmHammer/blob/b5adf9e243e32f3ab9c433c88c4204cbc23e0e70/Kernels/68k-VPW-Asm/Kernel.S#L73-L77)
name PF4 as the programming-voltage bit and use the same Port F register
addresses. The following comparison is sourced from that kernel, not the
factory ROM:

| Register | Factory application | Kernel Intel unlock | Kernel Intel lock |
|---|---:|---:|---:|
| DDRF | `F8` | `F8` | unchanged by lock |
| PFPAR | `02` | `00` | unchanged by lock |
| CSBARBT / CSBAR0 | `0006` | `0007` | `0007` |
| CSORBT | `6820` or `6860` | `6820` | `6820` |
| CSOR0 | `7060` | `7060` | `1060` |
| PORTF0 | `28` initially, shadow updates | `18` | `00` |

The kernel's size field 7 opens a 1 MiB chip-select window; it does not
establish additional physical flash capacity. The kernel intentionally
uses whole-byte PORTF0 writes rather than applying the application shadow.
`18` asserts both PF4 and PF3, while `00` clears both. The source
identifies the intended voltage control; board continuity and voltage
measurements are still needed to isolate the physical role of each bit.

- [ProcessFlashID](https://github.com/PcmHammer/PcmHammer/blob/b5adf9e243e32f3ab9c433c88c4204cbc23e0e70/Kernels/68k-VPW-Asm/Kernel.S#L422-L473)
  configures the write-cycle select, obtains the chip identifier and returns
  the device to read-array mode. It disables CS0 on exit. It does not
  assert Vpp in this routine. Command-interface writes therefore do not
  imply nonvolatile programming.
- [IntelFlashUnlock](https://github.com/PcmHammer/PcmHammer/blob/b5adf9e243e32f3ab9c433c88c4204cbc23e0e70/Kernels/68k-VPW-Asm/Kernel.S#L909-L957)
  configures those controls and asserts the voltage request, then waits
  while servicing the watchdog.
- [IntelEraseSector](https://github.com/PcmHammer/PcmHammer/blob/b5adf9e243e32f3ab9c433c88c4204cbc23e0e70/Kernels/68k-VPW-Asm/Kernel.S#L1018-L1052)
  and [IntelWriteSector](https://github.com/PcmHammer/PcmHammer/blob/b5adf9e243e32f3ab9c433c88c4204cbc23e0e70/Kernels/68k-VPW-Asm/Kernel.S#L1073-L1114)
  call unlock, issue their respective Intel operations, poll status with
  bounded loops, return to read-array mode and call
  [IntelFlashLock](https://github.com/PcmHammer/PcmHammer/blob/b5adf9e243e32f3ab9c433c88c4204cbc23e0e70/Kernels/68k-VPW-Asm/Kernel.S#L969-L999)
  to disable the write-cycle select and voltage request.
- [ProcessMode35](https://github.com/PcmHammer/PcmHammer/blob/b5adf9e243e32f3ab9c433c88c4204cbc23e0e70/Kernels/68k-VPW-Asm/Kernel.S#L1133-L1148)
  is a separate memory-read path; it passes the address and length to
  the block sender without enabling programming voltage.

Intel's [automotive A28F400BX datasheet](https://downloads.bl4ckb0x.de/download.intel.com/design/archives/flash/docs/29050101.pdf)
§3.3 describes the command interface, programming state machine, required
12 V Vpp and additional boot-block protection. The factory resident
diagnostic read service is covered separately in [readback.md](readback.md).
No resident factory erase/program implementation has been established.
The confirmed programmer implementation is the uploaded RAM kernel.

## Reproduction

Use the private [identified donor](reference.json); neither the BIN nor
vehicle-specific payload is added to the public repository.

```sh
export BLACKBOX_BIN=blackbox/private/BlackBox_512KiB_16263425.bin
python3 blackbox/flash_access.py "$BLACKBOX_BIN"
python3 -m unittest discover -s blackbox -v
```

The extractor checks the exact image identity before examining instructions,
verifies literal occurrence screens and the source-table/branch/call
signatures, then compares its generated CSV with the checked-in snapshot.
Use `--emit` for a new output directory. No live PCM commands, writes to
the image, programming voltage or factory programming session are exercised.
