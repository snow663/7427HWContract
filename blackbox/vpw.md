# OS 16263425 · J1850 message path

The [SCI configuration](sci.md) leaves the UART disabled. A separate path moves messages through a status/command address and an adjacent data byte. **Application vector 25 leads to a length-prefixed receive queue, a worker and a message dispatcher.** On transmit the firmware holds one byte so it can mark the last transfer.

The [reference image](reference.json) and the physical 16250279 remain separate. [PCM Hammer 2.0.0, Black Box register definitions](https://github.com/PcmHammer/PcmHammer/blob/2.0.0/Kernels/68k-VPW-Asm/Common-Assembly.h#L40-L45) independently associate these addresses with J1850. Its [controller list](https://github.com/PcmHammer/PcmHammer/blob/2.0.0/Apps/PcmLibrary/ECU/Controllers/BlackBox.cs#L31) associates 16263425 with service numbers 9366810 or 9355699. This supports a family comparison. It does not establish what is installed on the pictured board, which IC owns the port or how the traces reach the connector.

## Address and width

| CPU operand | Read | Write |
|---|---|---|
| `$9000.W` byte | Status byte | No stand-alone byte write found |
| `$9000.W` word | High byte includes status class, low byte carries data or an event | Control word, or high control byte and low data byte |
| `$9001.W` byte | No stand-alone byte read found | Continuation data |

`.W` on an address specifies the short address encoding. The instruction selects the transfer width. On this big-endian CPU the low byte of a word at `$9000` occupies `$9001`. A direct long write at `$001ADC` explicitly uses `$00FF9000`. Short encodings produce `$FFFF9000` or `$FFFF9001`. The replay aliases those spellings using their low 24 bits.

[vpw_accesses.csv](vpw_accesses.csv) lists 60 direct instructions from 78 aligned occurrences of the low words. The exclusions are six data-region `9000` hits, one immediate divisor at `$063FBC` and eleven `9001` arithmetic opcode hits. The table distinguishes 34 boot sites from 26 application sites. A matched instruction may be conditional or dormant. This is not a census of computed addresses. [serial_calls.csv](serial_calls.csv) indexes 246 absolute-long JSR sites for selected helpers, including 135 calls to the byte stager. A vector callback or indirect jump will not appear as a JSR to its final destination.

## CPU-side interface: parallel DLC, not UART or SPI

The application SIM initialization independently explains the port at
`0xFF9000–0xFF9001`. Starting with the [identified donor](reference.json),
the call chain `020852 → 042542 → 04FF5C` reaches these word writes:

| Instruction PC | ROM word source | CPU bus destination | Value |
|---|---|---|---|
| `04FFEC` | `0232B6` | `FFFA46` (CSPAR1) | `00EE` |
| `05004C` | `0232D6` | `FFFA64` (CSBAR6) | `FF90` |
| `050054` | `0232D8` | `FFFA66` (CSOR6) | `F820` |
| `0500A8` | `0232B4` | `FFFA46` (CSPAR1), fallback | `00A2` |

The reset instruction at `000806` also initializes CSPAR1 to `00A2`.
The fallback at `0500A8` is reached when the signature comparison at
`050094` fails; see [flash access](flash_access.md). It leaves CS6's base
and option registers unchanged.

Under the [MC68332 SIM comparison model](https://www.nxp.com/docs/en/user-guide/MC68332UM.pdf)
(§§4.6, 4.8 and Appendix D), these values mean:

- CSPAR1 bits 1:0 = binary 10 in **both** branches: CS6 selects an
  8-bit external port. The CPU's 8-bit port uses DATA[15:8].
- CSBAR6 = FF90: block-size code 0 gives a 2 KiB selection window,
  `FF9000–FF97FF`. The two directly observed registers lie at its start;
  this does not prove every address in the window is separately decoded.
- CSOR6 = F820: MODE=1 (chip select synchronized to the M6800-type ECLK),
  BYTE=3, R/W=3 (read and write), SPACE=2 (supervisor space).
  This is a synchronous **parallel** peripheral access, not a synchronous
  serial link. An architectural word operation can require two byte bus
  cycles at an 8-bit port; do not assume an atomic physical 16-bit transfer.

Expected CPU-facing signals are CS6, the upper eight data lines, a low
address bit for register selection, R/W and ECLK, plus a receive interrupt
path. These are comparison-model signals, not a verified board netlist.
The vector-25 level-1 receive trace below supports the interrupt assignment
but does not identify the physical interrupt wiring.

The likely device family is the Delco J1850 data link controller (DLC).
[SAE's vehicle multiplex communication reference, Fig. 14.7](https://www.normsplash.com/Samples/SAE/187397787/R-340-en-2.pdf)
identifies the DLCP/MC68HC56 (parallel), DLCS/MC68HC57 (serial), and
DLC08A/MC68HC58 (selectable parallel or serial). The parallel interface
offers D[7:0], E, A0, R/W, CS and INT. This is a strong architectural
match, **not an identification of the installed IC**. The transceiver
and DLC logic may be integrated. Confirm the actual package marking,
continuity and voltage levels on the physical 16250279 before connecting
an external device; the donor OS is associated with other service numbers.

### PCM Hammer's independent CPU-side protocol

The [Black Box definitions](https://github.com/PcmHammer/PcmHammer/blob/b5adf9e243e32f3ab9c433c88c4204cbc23e0e70/Kernels/68k-VPW-Asm/Common-Assembly.h#L45-L53)
at develop commit `b5adf9e243e32f3ab9c433c88c4204cbc23e0e70`
give these byte aliases:

| Address | Read | Write |
|---|---|---|
| `FF9000` | J1850_Status | J1850_Command / J1850_Config |
| `FF9001` | J1850_RX_FIFO | J1850_TX_FIFO |

[VPWReceive](https://github.com/PcmHammer/PcmHammer/blob/b5adf9e243e32f3ab9c433c88c4204cbc23e0e70/Kernels/68k-VPW-Asm/Kernel.S#L1275-L1316)
polls the status byte (mask E0), reads FIFO bytes into MessageBuffer,
handles its completion path, and checks priority 6C/6D and destination
10 or FE. [MainLoop](https://github.com/PcmHammer/PcmHammer/blob/b5adf9e243e32f3ab9c433c88c4204cbc23e0e70/Kernels/68k-VPW-Asm/Kernel.S#L187-L223)
then dispatches by message byte +3 and, where applicable, submode +4.
[VPWSend](https://github.com/PcmHammer/PcmHammer/blob/b5adf9e243e32f3ab9c433c88c4204cbc23e0e70/Kernels/68k-VPW-Asm/Kernel.S#L1242-L1271)
writes 14 to the command port before the first TX FIFO byte, streams
intermediate bytes to the FIFO, writes 0C before the last byte, and
uses 03/00 followed by status polling and an RX completion-code read
for its flush. These are hardware-facing control values, not extra
bytes in the diagnostic payload.

Signal/data flow:

```text
PC / PCM Hammer → vehicle adapter → J1850 VPW bus
    → DLC transceiver / protocol logic → receive FIFO
    → CS6-selected 8-bit parallel bus → CPU32
    → stock interrupt/queue/dispatcher OR uploaded RAM kernel
    → flash read / program routines (separate hardware controls)
```

The DLC supplies framed byte and status information; the CPU interprets
the diagnostic command. The PC-to-adapter interface is a different
link. The RAM kernel polls the controller directly rather than relying
on the stock receive queue or scheduler. See [SCI and QSPI](sci.md)
for the distinct on-chip serial peripherals and [flash access](flash_access.md)
for the separate chip-select and programming-voltage controls.

### Preferred alternative access method: CPU32 BDM

For bench reverse engineering, direct processor access and recovery
research, investigate native **Background Debugging Mode (BDM)** first,
after obtaining a read-only baseline through PCM Hammer if supported.
BDM is a dedicated synchronous debug interface, not the SCI UART, QSPI
or J1850. The MC68332 manual §5 describes entering debug mode and
[Motorola AN1230](https://www.nxp.jp/docs/en/application-note/AN1230.pdf)
provides CPU32 memory/register access and debug-interface driver examples.

| Method | Role in this project | Constraint / status |
|---|---|---|
| PCM Hammer / existing DLC | First stock backup and ordinary programming | Uses the existing diagnostic and RAM-kernel path; physical target support and successful read still need confirmation |
| Native CPU32 BDM | Preferred independent investigation/debug interface | Exact GM-marked MCU, exposed pins, reset/enable state and target voltage are unverified |
| SCI + custom RAM kernel | Preferred simple serial transport if BDM unavailable or a running CPU transport is desired | SCI is disabled in both stock setups; pin routing and a way to start the new kernel must be verified |
| DLC replacement/emulation | Protocol/hardware research when an alternate route is not suitable | Requires a bidirectional parallel interface, timing, interrupt behavior and avoiding contention with the installed controller |
| QSPI | Not a first-choice alternative | Already used by factory software; other attached devices and their ownership remain unresolved |

Bench sequence: (1) read the physical target twice using the supported
PCM Hammer path, compare hashes and keep an untouched backup; (2) identify
the MCU and trace candidate BDM/debug signals (BKPT/DSCLK, DSI, DSO,
FREEZE, RESET, reference/ground) with power removed, then verify logic
levels before attaching any adapter; (3) with actuator outputs disconnected,
try only debug entry and read-only CPU register/known flash reads at
`0x000000` and `0x020004`, comparing to the physical backup, not assuming
this donor matches; (4) if independently verified, extend to RAM and
peripheral observation, avoiding reads of destructive FIFO registers
until their side effects are understood. BDM halts normal program
execution and watchdog/reset behavior must be checked on this hardware.
No debug connection, flash write, or erase is validated by this document.
If BDM is unavailable, retain the known VPW transport and investigate
a RAM-resident SCI echo/read-only kernel separately.

## The two level 1 handlers

| Decision | Boot vector 25, `$001396` | Application vector 25, `$056BA2 → $056C00 → $049BC0` |
|---|---|---|
| First status | `$00139E → $00208E`, read at `$002094` | Read at `$049BCE` |
| Bit 3 set | Write `$E000` at `$0013B0`, exit through RTE | Set `$B2FC`, stage `$E000`, call `$0651F8`, write at `$049BFA`, exit through dispatcher |
| Bit 3 clear | `$0013BC` copies a long from `$9854` to `$FF985E` if bit 2 is set | `$049C06` clears `$B2FC` and `$B2FD` |
| Upper three bits zero, low two equal 1 | `$0013E2 → $001556` services pending TX | `$049C26 → $05DFE4` services pending TX |
| Upper three bits equal 3 | `$0013F0 → $0005DE` takes a separate fixed-read path | `$049C38` reads two words. A further test gates extra reads and a reply. Both paths call `$063C1E` |
| Fresh status class 2, 5, 6 or 7 | `$00142E → $00147C`. A nonzero return calls `$001992`. Resample via `$00143E` | `$049DA8 → $051F84`. Resample at `$049DB4` and loop while eligible |

Class means `status >> 5`. The second decision uses a **fresh read** at `$0013F6 → $00208E` or `$049D70`. The bit-3-set path skips it. These labels describe the branches. Error names and physical interrupt timing remain unverified.

The boot reader handles class 2 at `$0014FC`. It increments a byte count and stores the low data byte through a clamped 1–12 index at `$97FF + index`. The terminal path at `$0014A6` inspects the low byte, requires data and stores the accepted count at `$980C` and a flag at `$980D`. The clamped store alone does not cap the running counter. The boot TX routine uses `$981E` for remaining count, `$9830` for source and `$9828` for the sum.

## Application receive and handoff

1. At `$0426EA` the port receives `$1802`. The call at `$0426F2` enters `$05CF5C`, which calls `$0649D2` to clear state and repeat that write. `$05CFAC` clears 30 words from `$B318`. Three long pointers start at `$00FFB318`. The cursor wrap test uses base + `$2F`, **not the extent of the initial clear**.
2. `$051F9A → $058BEE → $05F654` adapts raw status. The last helper maps a nonzero class to D0 bit 7, low two bits equal to 3 to bit 1, and low two bits nonzero to bit 0. It also handles the bit 3 condition. The caller uses the returned flags, not every bit of D0.
3. If bit 7 is set, `$058C10` reads one word. For classes 5–7 of that word it marks a control event in the returned high byte. Low-byte bit 7 and the test `(low & $30) == $30` drive the two event flags. Otherwise it returns the data byte. A changing device can supply a different class on the word read than on the earlier byte read.
4. On data, `$05208C` preincrements the working cursor. It checks full and reader collision **before** storing the low byte at `$0520B2`. A collision calls `$063C1E` and rewinds. An event with low flag bit 7 rewinds to the record start at `$051FCC`. The low flag bit 6 path at `$051FDE` handles a separate completion case. Neither publishes the ordinary receive record.
5. On an accepted end event, `$052042` stores the low byte of cursor minus start at the record start, advances past the data and wraps the next start if it exceeds `$FFB347`. Equality with the reader sets the full flag. `$05207E` publishes the new boundary. `$052084 → $0660A0 → $063CC6` posts the synchronization object at `$FFB300`.
6. Startup `$06340A → $06320C` supplies worker entry `$065EBC` to the task setup. The worker waits on that same object via `$0627F0`, calls `$0399D2`, then loops. At `$039C40` a class selects a handler from a longword table at `$02330E`. Entries 1 and 2 point to `$039C4A` and `$039C82`. After length checks the respective calls at `$039C78` and `$039CA2` pass record byte +4 to `$023BE8` or `$04F3D8`. Consumption at `$039ED0` adds length + 1, applies the same next-record wrap and clears the full flag.

| RAM | Role established by access order |
|---|---|
| `$B300 / $B304` | Wait object and signed count. Post increments the count. Wait decrements it |
| `$B318` | First record start. Byte 0 holds length. Bytes 1 onward hold data |
| `$B35A` | Reader, advanced by the consumer |
| `$B35E` | Boundary between committed records and the record under construction |
| `$B362` | Working cursor, reset to the boundary on discard |
| `$B366` | Full flag, disambiguates equal read and write pointers |

## Application transmit

`$061510` takes a byte in D0. It holds the newest byte in `$B316`. The phase byte is `$B317`.

| Phase on entry | Port operation | State after |
|---|---|---|
| 0 | None | Save D0 and advance to 1 |
| 1 | `$061540` writes a word with `[$023BE1] = $14` above the previous byte | Save D0 and advance to 2 |
| Above 1 | `$061560` writes the previous byte to `$9001` after `$0651F8` | Save D0 and retain phase |
| Separate finish call `$064D92` | `$064DAC` writes `[$023BE0] = $0C` above the held byte | Clear phase at `$064DB4` |

This explains how the final byte can carry its own control code. The control bytes are CPU-side metadata. They should not be counted as extra payload bytes on the wire.

- `$05E078` stages header bytes and invokes `$03CB9E`. A nonzero result calls finish at `$05E0EA`. Its other path calls `$065110` to clear the phase and issue `$E000`.
- `$05DFE4` takes pending data from `$A27A`, accounts for remaining bytes in `$A23A` and adds data to the word at `$A240`. The last two positions stage that sum high byte first. It checks the status flags before finish at `$05E04A`. The sum is a property of this software path. A physical-layer CRC is outside this trace.
- The class 3 response finishes at `$049D5E`. The next helper `$063C1E` writes `$0300`. The full-queue branch also uses this helper.

## Reproduction and limits

Run the standard-library checks in the [README](README.md#reproduce). An optional [offline replay](replay_serial.py) executes the donor routines with Unicorn 2.1.4 using its M68020 backend. It maps a read-only image, aliases the peripheral addresses, scripts the device reads and observes memory writes. It does not require a serial adapter.

| Offline case | Checked result |
|---|---|
| Boot and application QSM setup | 16 boot word writes and 8 application moves match the extracted table |
| QSPI start and completion | Both source offsets, both copy widths, counts 0 and 3. Completion clears the flags and posts the descriptor event |
| TX inputs `A1 B2 C3` followed by finish | Word `14A1` at `$9000`, byte `B2` at `$9001`, word `0CC3` at `$9000`. Phase returns to 0 |
| Boot receive | Three class-2 data words plus a synthetic end event produce length 3 at `$980C` |
| Application receive | `03 A1 B2 C3` at `$B318`, next record `$B31C`. Worker consumes one notification and reaches `$039A04` with A4 pointing at the record |
| Boundary and negative cases | A record starting at `$B344` wraps the next start to `$B318`. Discard, full, bit 3 and idle cases post no record. Full writes `$0300`, bit 3 writes `$E000` |

The TX and RX stimuli are separate synthetic tests. The synthetic three-byte queue tests stop before handling the example payload. The separate [readback cases](readback.md) execute the worker and a response scheduling pass. It does not simulate interrupt arbitration, the wire, a live scan tool, CPU timing or the complete scheduler. A passive capture paired with a board trace would test the device assignment and status meanings.
