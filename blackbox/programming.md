# Black Box · PCM Hammer programming exchange and host interface

This records the programming sequence for PCM Hammer's Black Box profile, including the service $27 security calculation and a proposed GT60 transport investigation. It is separate from the factory-ROM disassembly. The pinned source is PCM Hammer develop commit [92df66bd7a033e4a78e21ea7e8ddf5c3603d64f4](https://github.com/PcmHammer/PcmHammer/tree/92df66bd7a033e4a78e21ea7e8ddf5c3603d64f4); source locations below refer to that revision.

**Evidence boundary:** the reference donor is OS 16263425 ([manifest](reference.json)), not a read of the physical PCM service number 16250279. The board photograph suggests an Intel AB28F400BX. The actual chip identifier, boot source, CPU derivative, target OS, and all physical write behavior remain bench-unverified. The examples are explanatory wire-format illustrations, not an instruction to erase the target.

## 1. Responsibility at each layer

```text
Host: PCM Hammer or independent open-source client
    -> tablet/PC-to-VCM command and data transport
VCM: VPW transceiver, framing, capture, buffering and timing
    -> SAE J1850 VPW message (10.4 or optionally 41.6 kbps)
PCM DLC: status/command register FF9000, data FIFO FF9001
    -> CPU32-facing 8-bit parallel port selected by CS6
PCM CPU: factory diagnostic session -> uploaded RAM kernel
    -> flash bus, write-cycle chip select, Vpp request, command words
Intel flash: internal erase/program state machine
```

J1850 VPW is a vehicle communication protocol, whereas SAE J2534 defines a pass-through programming interface between an application and a compatible adapter. They are not two alternative vehicle-side protocols. A serial link between the tablet and its VCM could implement a vendor-specific transport for VPW or many other vehicle protocols without directly implementing the J2534 PC API. See [CPU-side DLC evidence](vpw.md#cpu-side-interface-parallel-dlc-not-uart-or-spi), [SCI/QSPI](sci.md) and [flash controls](flash_access.md). The factory SCI is disabled in the investigated image; neither SCI nor QSPI is the observed CPU-to-J1850 DLC path.

## 2. Programming session in order

Messages below are hexadecimal bytes at PCM Hammer's software message boundary, excluding wire framing and J1850 CRC. A normal addressed request starts `6C 10 F0` (physical header, PCM address, tool address); the reverse reply starts `6C F0 10`. Extended data blocks use the `6D` header. The frame-level CRC, block additive checksum and flash-region CRC32 are distinct integrity layers.

| Stage | Host action | PCM-side action/response |
|---|---|---|
| 1. Identify and preflight | Establish VPW 1x; query OS ID and validate image, size and integrity. Save a verified physical-target backup before any destructive trial. | Factory diagnostic dispatcher returns OS information. For the donor, request `6C 10 F0 3C 0A` produced `6C F0 10 7C 0A 00 F8 29 01` (16263425) in the offline replay. |
| 2. Quiet and maintain session | Request suppression of normal traffic, service $28, and send tool-present notifications ($3F). | Factory firmware handles diagnostic session/traffic controls. |
| 3. Authorize | Request security seed ($27 01); calculate the algorithm-16 key on the host; send key ($27 02). | Factory firmware compares the received key to a separately cached QSPI word, then reports security status and sets session authorization. See [factory trace](security.md). |
| 4. Optional speed switch | Request high-speed permission ($A0), then begin high speed ($A1) after agreement; change the adapter's VPW speed. | If supported and accepted, VPW changes from 10.4 to 41.6 kbps. The host can remain at 1x when the adapter lacks 4x support or 4x is disabled. An actual refusal may abort the switch. |
| 5. Download and execute RAM kernel | Request $34 upload permission, transfer $36 blocks highest address first, and use execute flag $80 on the final lowest-address block. | Factory firmware admits RAM download and execution. Black Box kernel base is `FFC300`, with no separate loader. |
| 6. Identify running kernel and flash | Query $3D 00 kernel version, $3D 01 flash ID, and $3D 03 OS ID as applicable; determine correct physical sector layout. | RAM kernel services the DLC directly at FF9000/FF9001 rather than using the factory scheduler. It identifies the flash and services the watchdog. |
| 7. Compare | Calculate the file region CRC32 and query the matching flash CRC with $3D 02. | Kernel calculates CRC over requested flash addresses. Matching ranges can be skipped. |
| 8. Erase | For each selected mismatched physical erase sector, send $3D 05 with sector address and wait for success. | Kernel enables flash write access and voltage request, commands chip erase, checks status, restores read-array mode and locks flash access. |
| 9. Program | Send successive $36 00 payload blocks within the erased sector; wait for each result. | Kernel validates block sum, programs data using flash-specific routines, polls chip status, reports success/failure. |
| 10. Verify and restart | Compare all relevant flash ranges again; perform bounded further passes for mismatches. Exit kernel ($20), restore 1x and normal communication. | CRC verifies written content, then kernel exits/resets; normal firmware can restart from flash. |

### Important Black Box write-policy limitation

The [Black Box profile](https://github.com/PcmHammer/PcmHammer/blob/92df66bd7a033e4a78e21ea7e8ddf5c3603d64f4/Apps/PcmLibrary/Misc/PcmInfo.cs#L785-L807) specifies 512 KiB, algorithm 16, `Kernel-BlackBox.bin`, base `FFC300`, no loader, flash ID and CRC support, maximum kernel block size 4096, read and full-write support, but `IsSupportedWriteBySegment = false`. The older [2.0.0 definition](https://github.com/PcmHammer/PcmHammer/blob/2.0.0/Apps/PcmLibrary/ECU/Controllers/BlackBox.cs#L5-L27) has the same distinction. [WriteManager](https://github.com/PcmHammer/PcmHammer/blob/92df66bd7a033e4a78e21ea7e8ddf5c3603d64f4/Apps/PcmLibrary/WriteManager.cs#L1007-L1015) explicitly rejects calibration-only, OS+calibration+boot, and parameter-only write types for that profile. This is the program's current policy; it is not evidence that the flash cannot erase one sector.

The normal full-write algorithm compares CRCs and skips matching sectors. Thus, a full-sized image derived from a byte-exact backup of the same target, with appropriate checksums corrected and only the intended calibration bytes changed, may result in only its calibration sector being erased and programmed. This is not a dedicated calibration-only mode. A full clone of a different donor may change other sectors including target-specific parameters and OS. Parameter data may also change during PCM use. Verify the complete comparison plan before allowing an erase; do not use force-write-all or assume a donor with similar hardware is interchangeable.

### Upload and transfer formats

From [Protocol.ReadWrite.cs](https://github.com/PcmHammer/PcmHammer/blob/92df66bd7a033e4a78e21ea7e8ddf5c3603d64f4/Apps/PcmLibrary/Messages/Protocol.ReadWrite.cs#L8-L91):

```text
34 upload request:
6C 10 F0 34 00 LL LL FF C3 00
                      ^^^^^^^^ RAM base FFC300
74 positive permission response

36 block:
6D 10 F0 36 TT LL LL AA AA AA [DATA...] SS SS
```

- `TT`: $00 copy, $80 copy and execute for final RAM upload, $44 test flash transfer without nonvolatile programming.
- `LL LL`: payload byte count, big endian.
- `AA AA AA`: 24-bit destination, big endian.
- `SS SS`: 16-bit additive sum modulo 65536, big endian, over the submode, length, address and payload (message offset 4 through last data byte). This is not the VPW wire CRC.

[Vehicle.PCMExecute](https://github.com/PcmHammer/PcmHammer/blob/92df66bd7a033e4a78e21ea7e8ddf5c3603d64f4/Apps/PcmLibrary/Vehicle.Kernel.cs#L530-L703) claims no more than 4096 bytes in the $34 request, sizes real blocks according to interface capacity minus the 12-byte packet overhead, transfers from high addresses down, and executes the final block. $76 indicates a successful transfer when validated by the relevant host parser; refusals and timeouts must be handled. $34 permission does not itself turn on Vpp. The $A0/$A1 speed negotiation is implemented in [VehicleSetVPW4x](https://github.com/PcmHammer/PcmHammer/blob/92df66bd7a033e4a78e21ea7e8ddf5c3603d64f4/Apps/PcmLibrary/Vehicle.Kernel.cs#L708-L859).

### Kernel flash and CRC commands

| Service / submode | Function |
|---|---|
| `3D 00` | Kernel identity/version |
| `3D 01` | Flash chip identifier |
| `3D 02` | Flash region CRC32 (3-byte length, 3-byte starting address) |
| `3D 03` | OS ID from running kernel |
| `35` | Kernel block read, e.g. for a backup |
| `3D 05` | Erase physical sector (3-byte sector address) |
| `36 00` | Flash programming block |
| `36 44` | Test write transfer, no erase or actual flash program in test workflow |
| `20` | Exit kernel |

Example CRC request covering the Intel-layout candidate calibration range:

```text
TX 6C 10 F0 3D 02 01 80 00 00 80 00
RX 6C F0 10 7D 02 01 80 00 00 80 00 [CRC32]
```

Length `018000` = 98,304 bytes, address `008000`. See [Protocol.Kernel.cs](https://github.com/PcmHammer/PcmHammer/blob/92df66bd7a033e4a78e21ea7e8ddf5c3603d64f4/Apps/PcmLibrary/Messages/Protocol.Kernel.cs#L91-L147).

The [Intel 28F400B bottom-boot definition](https://github.com/PcmHammer/PcmHammer/blob/92df66bd7a033e4a78e21ea7e8ddf5c3603d64f4/Apps/PcmLibrary/Misc/FlashChip.cs#L147-L162) for ID `00894471` uses these byte-addressed physical sectors. Only adopt this map after confirming chip ID:

| Inclusive addresses | Size (KiB) | PCM Hammer range type |
|---|---:|---|
| 000000–003FFF | 16 | Boot |
| 004000–005FFF | 8 | Parameter |
| 006000–007FFF | 8 | Parameter |
| 008000–01FFFF | 96 | Calibration |
| 020000–03FFFF | 128 | OS |
| 040000–05FFFF | 128 | OS |
| 060000–07FFFF | 128 | OS |

The donor low segment directory spans `008000–01491B` (see [segments.csv](segments.csv)). Its logical segment bounds are not the physical erase-sector bounds. Preserve all intended bytes in a changed erase sector, including bytes outside the logical spans.

The kernel's Intel erase dispatcher parses a 24-bit sector address, checks the manufacturer ID and calls IntelEraseSector. A successful candidate-sector erase reply is `6C F0 10 7D 05 00 00`; offset 5 is the status checked by the host, and the exact role of the trailing byte is not established here. Internally, the kernel's Intel unlock configures the SIM write chip select and sets PORTF0 to $18 (PF3 and PF4 both asserted), allowing the on-board Vpp path to settle while servicing watchdog. The exact physical role of each port bit still needs board measurements. It issues $5050 (clear status), $2020 (erase setup), $D0D0 (confirm) and $7070 (read status), polls ready bit 7 and checks the result; $FFFF restores read-array mode and it locks the write-cycle and voltage controls.

A hypothetical 1024-byte programming block at the start of the calibration sector has the form:

```text
6D 10 F0 36 00 04 00 00 80 00 [1024 bytes] [SUM16]
positive kernel result: 6C F0 10 76 00 00
```

For this Intel flash the kernel programs words with the $5050 / $4040 / DATA16 / $7070 command sequence, checks the status and locks the flash afterwards. Real payload sizes depend on the adapter/kernel limits; 1024 is an illustration, not a mandated size. The flash programming voltage (Intel datasheet 12 V Vpp) is a PCM-local control, not VPW or an external programming voltage fed through the diagnostic connector. Do not apply voltage to unknown pins.

Sources: [erase dispatcher](https://github.com/PcmHammer/PcmHammer/blob/92df66bd7a033e4a78e21ea7e8ddf5c3603d64f4/Kernels/68k-VPW-Asm/Kernel.S#L503-L542), [erase and program routines](https://github.com/PcmHammer/PcmHammer/blob/92df66bd7a033e4a78e21ea7e8ddf5c3603d64f4/Kernels/68k-VPW-Asm/Kernel.S#L1018-L1114), [mode $36](https://github.com/PcmHammer/PcmHammer/blob/92df66bd7a033e4a78e21ea7e8ddf5c3603d64f4/Kernels/68k-VPW-Asm/Kernel.S#L1166-L1229), [host write session](https://github.com/PcmHammer/PcmHammer/blob/92df66bd7a033e4a78e21ea7e8ddf5c3603d64f4/Apps/PcmLibrary/VpwKernelSession.cs#L246-L326), [five-pass comparison and write plan](https://github.com/PcmHammer/PcmHammer/blob/92df66bd7a033e4a78e21ea7e8ddf5c3603d64f4/Apps/PcmLibrary/KernelWriter.cs#L79-L285). See also [flash_access.md](flash_access.md) for the earlier register audit.

## 3. Security access: Black Box algorithm 16 ($10)

The factory challenge/response uses a two-byte seed and two-byte key, high byte first. The tool supplies the calculated key; it does not supply Vpp or program flash as part of security access.

Illustrative exchange, with seed chosen solely as a worked example:

```text
TX 6C 10 F0 27 01
RX 6C F0 10 67 01 12 34
TX 6C 10 F0 27 02 53 F2
RX 6C F0 10 67 02 34
```

The [host protocol parser](https://github.com/PcmHammer/PcmHammer/blob/92df66bd7a033e4a78e21ea7e8ddf5c3603d64f4/Apps/PcmLibrary/Messages/Protocol.Security.cs) recognizes security result codes at byte offset 5:

| Code | Interpretation |
|---|---|
| 33 | Security access denied |
| 34 | Security access granted |
| 35 | Invalid key |
| 36 | Number of attempts exceeded |
| 37 | Required delay not expired; short seed response $67 01 37 is also interpreted as already unlocked in some contexts |

The source itself qualifies the ambiguity of short $67 01 37; do not treat it as unconditional proof of unlock. A seven-byte response containing a genuine two-byte seed with high byte $37 is different. [Vehicle.UnlockEcu](https://github.com/PcmHammer/PcmHammer/blob/92df66bd7a033e4a78e21ea7e8ddf5c3603d64f4/Apps/PcmLibrary/Vehicle.cs#L381) implements bounded timeouts and session retry handling.

The [key algorithm implementation](https://github.com/PcmHammer/PcmHammer/blob/92df66bd7a033e4a78e21ea7e8ddf5c3603d64f4/Apps/PcmLibrary/Misc/KeyAlgorithm.cs) contains 256 table entries. Entry 16 is 13 bytes, the first of which is skipped by the interpreter:

```text
DB | 7E A0 0F | 14 6B 04 | 6B 00 05 | 4C 01 85
```

| Opcode and operands | Relevant operation | Worked value for seed 1234 |
|---|---|---|
| 7E A0 0F | Swap high/low bytes, add A00F | 3412 -> D421 |
| 14 6B 04 | Add 6B04, keep low 16 bits | 3F25 |
| 6B 00 05 | Rotate right 5 bits | 29F9 |
| 4C 01 85 | Rotate left 1 bit | 53F2 |

The additions combine to `(A00F + 6B04) & FFFF = 0B13`; the rotations combine to rotate right 4. Therefore the equivalent function, derived specifically for this table entry, is:

```c
#include <stdint.h>

uint16_t blackbox_key(uint16_t seed)
{
    if (seed == 0xFFFF)
        return 0xFFFF;  /* PCM Hammer's unprogrammed-parameter exception */

    uint16_t x = (uint16_t)((seed >> 8) | ((uint32_t)seed << 8));
    x = (uint16_t)(x + 0x0B13u);
    return (uint16_t)((x >> 4) | ((uint32_t)x << 12));
}
```

PCM Hammer treats seed FFFF as a non-standard unprogrammed parameter-block case and returns FFFF unchanged. This is a host-source observation, not a verified storage location in this donor.

Open [BlackBox_Seed_Key.html](BlackBox_Seed_Key.html) locally in a browser for the standalone offline calculator. It accepts hex digits (optionally prefixed with 0x), calculates immediately and has a copy button, with no network dependency or PCM connection. The exact HTML was checked against the original four operations for all 65,536 unsigned 16-bit seeds, including FFFF; zero mismatches. Worked example 1234 -> 53F2. No seed/key exchange has been attempted against the physical PCM.

**Factory-side follow-up:** [security.md](security.md) maps the exact donor's request dispatcher, formatter, QSPI completion, pending/authorization state, wrong-key count and timeout paths. The PCM compares the submitted key against FF9800; the seed is cached separately at FF9802. Both arrive from a two-word QSPI transfer. The donor's already-authorized seed reply is 67 01 00 00, while its short 67 01 37 is a required-delay response. An offline replay verifies these behaviors with synthetic words; actual external device identity, provisioning, physical timer duration and the target PCM remain unverified.

## 4. GT60 VCM and open-source host experiment

Reported hardware: an Android Foxwell GT60 scanner with a separate VCM board and tablet board, apparently linked through serial; a possible Lattice logic device in a roughly 144-pin TQFP package. These are owner observations/recollections, not verified device identification. The diagnostic-only versus programming-enabled product variants suggest a testable software/capability distinction; they do not establish that the installed VCM supports arbitrary raw VPW, 4x, or programming-length frames. Its host transport and protocol are unknown. No FPGA replacement or modification is justified yet.

For ordinary supported programming, favor the existing DLC and known PCM Hammer kernel; for independent CPU recovery/instrumentation, retain the [BDM-first research plan](vpw.md#preferred-alternative-access-method-cpu32-bdm). In the GT60 project my preferred sequence is:

1. Identify the VCM IC markings, connector pinout, ground and logic levels with noninvasive measurements; establish whether the tablet interconnect is UART, USB or another interface rather than guessing from the number of wires.
2. Passively capture both directions of tablet–VCM traffic during a known benign scan operation (VIN or OS ID query) on a bench PCM. Correlate that capture with the vehicle-side J1850 frames. Confirm framing, baud/flow control, message lengths, request IDs, and response/status representation. Avoid transmitting until levels and direction are known.
3. Implement only the verified transport in an original host client, beginning with VPW 1x and read-only identity queries. Compare repeated captures and responses against the stock tablet's behavior.
4. Establish whether the VCM accepts arbitrary VPW frames including extended messages, handles bus-level CRC/arbitration, preserves receive data and provides predictable buffer limits and timeouts. Treat J2534 compatibility as a separate host API layer.
5. With actuators disconnected, stable bench power and a confirmed recovery route, run PCM Hammer read-only/kernel read tests and compare two physical PCM dumps byte for byte. Validate file identity and keep untouched backups private.
6. Exercise non-destructive test-write transfers with the verified kernel and adapter; verify block sums, maximum supported frame length, response latency/timeouts, keepalives and retry behavior. Probe optional 4x only after 1x is reliable.
7. Only consider a real sector write after verifying chip ID, flash map, the original/modified image's sector comparison, the boot safety policy, authorization and physical recovery options. No calibration-only mode is implied by the current PCM Hammer profile.

For a separate discrete VPW interface, see the [electrical and timing fact-check](vpw_transceiver.md) and [RP2350 bench adapter plan](rp2350_adapter.md). The owner has RP2350 and LM317 hardware; this independent adapter is now the preferred bench development platform, with a USB-only charge-pump version planned as an alternative. GT60 reverse engineering is optional.

The VCM's role is message transport and timing; the host handles the seed/key calculation, kernel selection, sector comparison, write policy, payload construction and verification, and the PCM RAM kernel controls flash hardware. If the existing VCM can transport all required frames, no FPGA reprogramming is necessary. This is a design hypothesis to verify, not a result of a GT60 capture.
