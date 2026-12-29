# Factory service $27 and flash-access authorization · OS 16263425

## Scope and evidence

The exact 524,288-byte donor from [PCM Hammer TestData](https://github.com/PcmHammer/PcmHammer/blob/develop/Apps/Tests/TestData/BlackBox_512KiB_16263425.bin) was checked against the [manifest](reference.json): SHA-256 96944509df1f725a2b70af8ab8af9947c7fd7469efe9d9306679ac85ffd129cc. Git blob 1b9dc0fdeb7d766f20e36c82f0032c57dc5d6fb6. Static instruction tracing and isolated Unicorn 2.1.4 replay are separate evidence from physical hardware. All addresses below use the low 24-bit alias; CPU absolute-short RAM accesses sign-extend. This is not a trace from the user's physical PCM.

## Request, formatter, and pair storage

| ROM address | Observed role |
|---|---|
| 023BE8 / 021456 | Dispatch service 27 through the table entry to 023E6A. |
| 023E84–023EC4 | Read length-prefixed receive queue record; store subfunction at FFA25A; extract received two-byte key at FFA258. Seed request length 5; key request length 7, excluding wire CRC. |
| 023ECC–023EF2 | Check pending challenge FFA235, authorization FFA236 and delay state, then enqueue response descriptor 32 or return generic 22. |
| 021F3A / 0581FE / 05E078 | Descriptor 32 and scheduler/formatter dispatch. |
| 03AD9C / 0205A2 / 03AFFE | Service 67 response formatter; stage bytes using 061510. |
| 03B010 / 0648EC | Check delay, request QSPI descriptor 5 if cache not ready, wait for ready bit FFC4C3.5, then read seed word FF9802 at 064914. |
| 03B04C–03B060 | Return seed high then low; set pending flag FFA235. Already-authorized branch 03B034–03B03E instead returns 0000 and clears pending. |
| 03B07C–03B09C | Clear pending; call 066330 to read expected key word FF9800 and compare with received FFA258. Correct key (or an already authorized session) returns status 34 and invokes authorization setter 065E38. |

**Key architectural finding:** the factory service is not executing PCM Hammer's algorithm 16 to calculate a key from the seed at comparison time. It compares a separately cached 16-bit expected key to the incoming 16-bit value. Both words come from the QSPI receive path. Algorithm 16 remains the host's calculation. The origin/provisioning of the paired words and arithmetic, if any, in the responding logic have not been determined. Its physical integration is also unverified.

## CPU-side QSPI trail

* QSPI worker 02B372 dispatches selector 5 via table entry 02335A to 02B600. It selects TX word table 022316 (first word 0DFC), RX destination FF9800, descriptor 02240A, receive count 2, and submits request structure FFC13A via 063B3E → 05EC0E.
* 05EC0E copies the command and transmit tables into QSM RAM and configures the QSPI peripheral. 02B642 waits for completion; 02B648 sets FFC4C3.5, the cache-ready flag.
* Vector 65 points to 05EB86. The completion handler retrieves RX data from FFFD02 and calls 0662B6 at 05EBD4/05EBD6 to copy exactly two words into FF9800 and FF9802. The isolated replay verifies this copy with synthetic words.
* A separate checksum path (05F36C–05F3A8) reads both words through the same getters and adds them, corroborating the separate values.
* This is the CPU's **internal board QSPI path**, not the CPU-to-J1850 interface. The latter is the parallel DLC port described in [vpw.md](vpw.md). Do not infer SPI opcode semantics, external chip identity, EEPROM layout, or randomness merely from the QSPI transfer.

### Physical integration hypothesis

The QSPI module itself is on-chip in the standard Motorola MC68332 architecture; whether the *responding logic* is another package, another die within the same package, or custom logic on the same die is not established by the firmware. The M68000 Family Programmer's Reference Manual (1992, including CPU32) specifies the CPU instruction model, not the custom GM peripheral implementation. Use the [MC68332 user manual, chapter 6 and appendix D](https://www.nxp.com/docs/en/user-guide/MC68332UM.pdf) to interpret the register values, without assuming the GM-marked MCU has the same pinout or integration.

Static decode of the selector-5 request, using the standard MC68332 register map:

| Evidence | Standard QSM interpretation |
|---|---|
| Application init 06311C–06312C: PORTQS=40, PQSPAR=7B, DDRQS=FE | MISO input, MOSI and select outputs; QSPI takes control of SCK when enabled. |
| Descriptor 02240A: SPCR0=8016, SPCR1=0201 | Master mode, 16 bits per programmed transfer, CPOL=0, CPHA=0, divider 22 (SCK = system clock / 44). |
| Command table 022276: C9 C9 49 | Three entries with the programmed width; first two hold select state, third releases. PCS[3:0] output levels 1001 (not an assumed active-low mask). |
| TX data table 022316: 0DFC 0000 0000 | Three 16-bit transmit words; completion copies receive entries 1 and 2, not entry 0. |
| Launch at 05EC82–05EC88 | Writes SPCR1 and enables the QSPI. |

With standard QSM semantics, the port baseline is PCS[3:0]=1000 (PORTQS=40), while this transaction uses 1001. PCS0 is the only select-level change relative to that baseline; its logical level changes low to high while the transaction is active. Actual pin behavior must be measured, including any other PORTQS writes, board decoding, and custom MCU differences. This is stronger evidence of a conventional hardware serial transaction than a mere software read of the cached words, but it does not locate the responder physically.

Test by identifying package pins or tracing PCB continuity and passively capturing SCK, MOSI, MISO and the changing select signal at startup or when the cache refreshes. A matching transfer on board traces leading to a distinct IC would support the separate-device interpretation. No observed external transfer would be inconclusive without confirming the correct pins, trigger and cache state. Do not use stock MC68332 pin numbers for the custom GM controller before verifying its pinout.

## State and timing

| RAM | Role |
|---|---|
| FFA235 | Challenge pending |
| FFA236 | Authorization state |
| FFA258 | Received key, 16-bit |
| FFA1EE | Wrong-key count |
| FFB3D6 / FFB3D8 | Delay timestamp / period (1600 scheduler ticks in the normal initialization and second-failure paths) |
| FFA804 / FFB3F8 / FFB3FA | Session-active flag, time reference and 800-tick period |
| FF9D6E | Current 16-bit time counter |

Initialization at 062590 clears pending and failure count; normal state is locked with a delay. Certain startup conditions on FF9815 and ROM EFBC select a different initialization path; their physical meaning is not established. Authorization setter 065E38 also checks those conditions. The donor's EFBC byte is 00. No firmware modification or special startup state was used in the replay.

03B0B4 increments the wrong-key counter; first failure returns 35 and second returns 36, clears the counter and starts another 1600-tick delay. 03B0E4 emits 37 while the delay is active. 065850 evaluates elapsed unsigned 16-bit counter difference. 05A02A–05A048 checks the 800-tick session timer and calls cleanup 05E350, whose path at 05E38A invokes the authorization setter with zero and clears session state. Physical tick duration, complete scheduler interaction and boot behavior still need measurement; do not equate these values to milliseconds.

The donor returns service 67 subfunction 01 with two zero bytes when already authorized. Short 67 01 37 is a delay response in this ROM. This resolves the ambiguity for this donor, not for every PCM Hammer-supported controller.

## Services which test authorization (static)

| Service | Entry / gate | Finding |
|---|---|---|
| 34 | 0240C8 / 0240EE–0240F2 | Authorization required; locked path returns 33. Additional range, input and state checks. |
| 35 | 0241CE / 0241F4–0241F8 | Authorization required; locked path returns 33. Additional submode, state and range checks. |
| A0 | 0254E0 / 02551A | Authorization and other runtime limits determine high-speed permission. |
| A1 | 025538 / 02555E | Requires preceding A0 state FFA1ED; calls 0639AA and refreshes session timing. |

The successful stock 34 path validates a RAM range and calls 061F98, then 06629A via the indirect boot vector at 000438 (target 001A88). The boot path changes stack/vector setup and sends a 74 reply. Application service 36 at 0242BC rejects through the generic 22 path; the handoff to a separate boot context is consistent with the host's subsequent RAM upload. This is a static trace, not a full replay of that boot upload. The PCM Hammer kernel then controls local flash write select and Vpp as recorded in [flash_access.md](flash_access.md). Authorization is a prerequisite, not the operation that turns on programming voltage.

## Reproduce

```sh
python3 -m pip install unicorn==2.1.4
python3 blackbox/replay_security.py "$BLACKBOX_BIN"
```

The script opens the exact donor read-only, maps the two RAM address aliases to the same host buffer, and executes the original 68k routines with synthetic QSPI receive data. It stubs only the selected message queue / generic error / staging / completion boundaries and advances the time counter explicitly. Successful assertions cover initialization, exact two-word QSPI copy, delay, unsolicited key, first and second wrong-key status, post-delay challenge, correct-key state transition, already-authorized seed and key responses, and normal authorization setter clear. The full scheduler, peripheral handshakes, physical SPI device and flash programming are not emulated. Staged bytes are payload, not captured wire frames.

Next: identify the QSPI responder, including whether it is implemented on the physical board or within the MCU package, passively capture its startup and challenge/cache-refresh traffic, compare CPU-side bus and VPW captures, and measure timer units. The actual hardware and OS still need to be matched before using donor-specific addresses.
