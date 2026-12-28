# OS 16263425 · how flash data reaches J1850

**The donor contains a resident block-read service.** The same CPU also runs a separate read/write kernel when PCM Hammer takes that route. A request identifies a block. A full 512 KiB read is a series of transfers.

These are [donor](reference.json) results. The physical 16250279 has not been matched to this OS. The messages here show the bytes visible to the software, excluding adapter framing, wire CRC and the CPU-side FIFO control bytes. The leading length in the [receive queue](vpw.md) is inserted by firmware.

## Three fixed comparisons

The table describes the original queue-only replay. The [separate reset experiment](reset.md) repeats the two ordinary requests through the application vector and factory scheduler. It reproduces both replies and includes a no-request control.

The [general response fields and transmit trace](reset.md#interpreting-the-final-byte) explain the partial request echo, the final `$33` response code and the CPU-side `$0C33` port write.

| Request bytes | Offline result with the ordinary application queue |
|---|---|
| `6C 10 F0 3C 0A` | `6C F0 10 7C 0A 00 F8 29 01`. Identifier report. The last four bytes equal 16263425 in decimal |
| `6C 10 F0 35 01 00 04 02 00 04` | `6C F0 10 7F 35 01 00 04 02 00 33`. The resident handler received the request for the same four bytes and **denied** it in the test state |
| `6D 10 F0 35 01 00 04 02 00 04` | The ordinary queue did not dispatch to the resident block handler or produce a reply. This is the header used by the separate PCM Hammer kernel |

In the block requests, `35 01` selects the block service and subfunction, `00 04` is a big-endian count of four bytes and `02 00 04` is the 24-bit starting address `$020004`. The examples intentionally target the public OS identifier. They do not establish a valid programming session. None of these three tests starts a data stream.

The first route is the useful identity check before comparing an unknown board. A different OS ID calls for a new binary comparison. Even a matching ID does not establish byte-for-byte identity.

## The stock path

| Point | Evidence |
|---|---|
| Request reaches the CPU | Vector 25 callback `$049BC0` feeds the J1850 receive queue. The worker at `$065EBC` calls `$0399D2`. The physical message path reaches `$039C78 → $023BE8` |
| Service dispatch | `$023C04` indexes longwords at `$0213BA + 4 × service`. Entry `$0214AA` selects `$024B5E` for service `$3C`. Entry `$02148E` selects `$0241CE` for service `$35` |
| OS identifier | The selector table at `$021276` has entry 10 at `$02129E → $024CD0`. A longword load directly reads `$020004`. `$024D0A` copies four bytes to `$A247–$A24A`. `$A246` gets the count. The report formatter at `$03B1A8` stages selector and data through `$061510` |
| Block parser | The stock routine checks a ten-byte message and session conditions. It has a path to assemble a two-byte count in `$A23A` and a three-byte starting address in `$A23C`, and compares the inclusive end with `$07FFFF`. The code caps the count at 4096. The test request did not pass all conditions |
| Two-stage reply | The stock success path queues an acknowledgement through message descriptor 56 at `$021F76` (service `$75`). A subsequent completion event in the receive handler can call `$05BA90` at `$05202C`. This separates the acknowledgement from the block data. This path was traced statically |
| Data stream | `$05BA90` stages a `6D F0 10 36 01` header, count and address, then initializes the source pointer and running sum. `$05BB44` calls `$05DFE4`. The transmit-ready interrupt can call the same routine at `$049C26` |
| Actual read | `$05E006` loads the source pointer from `$A27A`. `$05E00A` reads a byte through A0. The code adds it to the software sum, stages a byte through `$061510`, and advances the pointer. Two final positions carry the sum, high byte first. `$05E04A` calls `$064D92` for the final port transfer |

The array read is an ordinary CPU memory access. The Intel flash does not parse a J1850 request. Its internal controller handles the electrical erase/program operations when supplied with the right commands by software. The [Intel 28F400BX family data sheet](https://downloads.bl4ckb0x.de/download.intel.com/design/archives/flash/docs/29050101.pdf) describes read-array mode and the command interface.

## What PCM Hammer supplies

The separate [flash-control comparison](flash_access.md) traces the factory chip-select and Port F configuration against a pinned newer PCM Hammer Black Box kernel. It distinguishes CPU write-cycle access from the voltage and command sequence used for nonvolatile programming.

The following source references are pinned to PCM Hammer 2.0.0. They describe the tool, independently of the stock application trace.

- [Black Box definition](https://github.com/PcmHammer/PcmHammer/blob/2.0.0/Apps/PcmLibrary/ECU/Controllers/BlackBox.cs#L10-L31) selects `Kernel-BlackBox.bin`, a 512 KiB address space, a 4096-byte kernel limit and no separate loader file.
- [Reader](https://github.com/PcmHammer/PcmHammer/blob/2.0.0/Apps/PcmLibrary/CKernelReader.cs#L99-L126) loads and executes the kernel. Its [read loop](https://github.com/PcmHammer/PcmHammer/blob/2.0.0/Apps/PcmLibrary/CKernelReader.cs#L186-L243) starts at zero and chooses block size from the interface limit, remaining bytes and kernel limit. The [request builder](https://github.com/PcmHammer/PcmHammer/blob/2.0.0/Apps/PcmLibrary/Messages/Protocol.ReadWrite.cs#L145-L157) and [VPW constants](https://github.com/PcmHammer/PcmHammer/blob/2.0.0/Apps/PcmLibrary/Messages/VPW.cs#L110-L123) explain the `6D` header. [ProcessMode35](https://github.com/PcmHammer/PcmHammer/blob/2.0.0/Kernels/68k-VPW-Asm/Kernel.S#L1014-L1036) sends the requested range from that running kernel.
- [Writer](https://github.com/PcmHammer/PcmHammer/blob/2.0.0/Apps/PcmLibrary/CKernelWriter.cs#L116-L134) also loads the kernel. The [sector dispatch](https://github.com/PcmHammer/PcmHammer/blob/2.0.0/Kernels/68k-VPW-Asm/Kernel.S#L478-L561) selects flash-specific code. [IntelEraseSector and IntelWriteSector](https://github.com/PcmHammer/PcmHammer/blob/2.0.0/Kernels/68k-VPW-Asm/Kernel.S#L906-L980) are in the assembly kernel. Running from RAM lets the CPU continue executing while the device is busy.
- The donor has no aligned matches for the two direct literal word-store forms used by that kernel for Intel program and erase setup. This narrow comparison cannot rule out another implementation, indirect command construction, internal ROM or other downloaded software. **Factory-resident erase and program routines remain unconfirmed.**

## Checks and limits

Use the [reproduction commands](README.md#reproduce). [serial_trace.py](serial_trace.py) verifies the image identity, tables, selected instructions and the narrow literal-store search. [replay_serial.py](replay_serial.py) uses fixed synthetic receive events, one worker iteration and one scheduler pass. The ID case models the metadata peripheral as ready. The two block tests start with zero-filled RAM and the normal queue initialization. The emulator never starts an authorized programming session, supplies a kernel or changes the donor. A missing reply on this one path does not exclude other device or boot paths. The success branch and the separate tool kernel were inspected as code only. No physical erase, write or dump was attempted.
