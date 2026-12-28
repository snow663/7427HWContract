# OS 16263425 · diagnostic response after reset

**The stock `$35` test still ends in `$33`.** Starting at the reset vector produced the same eleven bytes as the earlier [isolated queue test](readback.md). The identifier service returned the expected four bytes on a separate boot. Omitting factory startup in the earlier test therefore cannot by itself explain this result under the modeled conditions.

## Comparison

Each row starts with fresh memory and the same [read-only donor](reference.json). The early requests arrive after the receive worker blocks, interrupts are enabled and the first asynchronous QSPI transfer completes. The later requests arrive after 32 modeled timer rounds. A round supplies one periodic interrupt and one TPU channel 7 interrupt, servicing pending QSPI completions between events. Round numbers describe ordering only. They have no calibrated relationship to milliseconds.

| Run | Request point | First frame after that point | Round of frame |
|---|---|---|---:|
| No request | Early | `A8 53 10 04` | 7 |
| Identifier, `$3C $0A` | Early | `6C F0 10 7C 0A 00 F8 29 01` | 7 |
| Four-byte comparison, `$35` | Early | `6C F0 10 7F 35 01 00 04 02 00 33` | 7 |
| Identifier, `$3C $0A` | After round 32 | `6C F0 10 7C 0A 00 F8 29 01` | 35 |
| Four-byte comparison, `$35` | After round 32 | `6C F0 10 7F 35 01 00 04 02 00 33` | 35 |

The delayed boots already emitted `A8 53 10 04` at round 7. The comparison keeps this traffic separate. Both requests concern the OS ID at `$020004`, where `00 F8 29 01` equals 16263425. The firmware chose the negative response for the block service in both runs. This experiment does not identify which precondition determined the reply.

## What actually ran

1. The CPU started at `$000800` with supervisor stack `$00FFA000`. The boot sum loop at `$001B06` processed 171,032 words across all seven spans. Execution reached `$001B24` and the application at `$020800`.
2. The application loaded stack `$00FFBA00` and issued the vector-base load for `$040000`. It ran `$042542`, performed both `$1802` port initialization writes, initialized the queue at `$05CF5C` and started the scheduler. Worker `$065EBC` waited on `$FFB300`. At idle `$0653D6` the interrupt mask was zero and the signed wait count at `$FFB304` was −1.
3. Application vector 25 entered `$056BA2` and called `$049BC0`. The firmware wrote the length-prefixed record at `$FFB318`. After the interrupt returned, the scheduler resumed the worker at its wait, and `$0399D2` dispatched the record. The ten-byte case reached `$0241CE`. All three queue pointers advanced from `$FFB318` to `$FFB323` and the worker waited again.
4. An early request already reached its handler before the first timer round. The first visit to the transmit scheduler at `$058114` in round 3 produced no frame. The second visit in round 7 led to `$05E078`, eleven calls to `$061510` and a finish at `$064D92`. The CPU wrote word `$146C` to `$9000`, nine bytes to `$9001` and word `$0C33` to `$9000`. The final low byte is the observed status. No block data stream started.

## Interpreting the final byte

**The response reports security access denied.** [SAE J2190, June 1993](https://doi.org/10.4271/J2190_199306), §5.28.1–2 and Figure 35 place the response code last in a `$7F` general response. Section 5.28.4, Figure 37B assigns that meaning to `$33`. The standard allows the intervening bytes to echo part of the request. This gives a period reference for interpreting the observed frame.

| Frame bytes | Interpretation |
|---|---|
| `6C F0 10` | Response header |
| `7F` | General response |
| `35 01 00 04 02 00` | First six request data bytes echoed in order |
| `33` | Response code |

The receive record contained the complete ten-byte request, including its trailing `04`. That byte falls outside the six-byte echo. The replay checks the full receive record and the echoed prefix independently.

### Transmit trace

On the last call to the shared byte stager at `$061510`, D0.B already held `$33`. The pending byte was `$00` and the phase was 2. The CPU sent that pending byte to `$9001` and held the new byte at `$B316`. The replay then observed all eleven instructions of the common frame finisher in order.

| PC | Operation | Effect on this reply |
|---|---|---|
| `$064D92` | `LINK.W A6,#-2` | Reserve a two-byte local |
| `$064D96` | `MOVE.W SR,-(A7)` | Save the status register |
| `$064D98` | `ORI.W #$0700,SR` | Raise the interrupt mask |
| `$064D9C` | `MOVE.B $B316.W,D3` | D3.B receives `$33` |
| `$064DA0` | `MOVE.B $023BE0.L,-2(A6)` | Write the high control byte `$0C` |
| `$064DA8` | `MOVE.B D3,-1(A6)` | Write the low data byte `$33` |
| `$064DAC` | `MOVE.W -2(A6),$9000.W` | Write `$0C33` to the port |
| `$064DB2` | `MOVE.W (A7)+,SR` | Restore the status register |
| `$064DB4` | `CLR.B $B317.W` | Return transmit phase to zero |
| `$064DB8` | `UNLK A6` | Release the local |
| `$064DBA` | `RTS` | Return to the caller |

The identifier replies used the same instructions and ended with `$0C01`. Background frames ended with `$0C04`. The high byte is port control, while the low byte comes from the staged data. In all five boots the input bytes to the transmitter matched the decoded port frames, including the earlier background traffic in the delayed runs.

This establishes the origin of the port word and the meaning of the status. The trace starts at the shared transmitter. It leaves the internal service decision and any CPU register return value from the service unresolved.

## Hardware model

[replay_reset.py](replay_reset.py) uses the read-only ROM mapping and shared address aliases from [replay_serial.py](replay_serial.py). The new harness starts with zeroed memory and supervisor SR `$2700`. It uses the initial stack and PC from image offsets 0 and 4. Each interrupt saves the actual idle SR, PC and vector offset in a four-word frame. The destination comes from the application vector table. The host checks that the same frame returns intact, then executes the interrupted instruction and lets the scheduler run to its next idle.

| Boundary | Model used |
|---|---|
| Extra board addresses | Zero-initialized data pages at `$094000`, `$0C8000` and `$0CC000` retain CPU writes. The first read at `$050094` sees no expansion signature. Device identities remain open. |
| TPU host requests | Reading the host request fields at `$FFFE18–1B` reports completion. Plain RAM left the CPU polling at `$04E77C`. No TPU microcode or crank input is simulated. |
| QSPI | Five polled transfers finish on status reads. Without completion the first loop waits at `$047E02`. In interrupt mode each outstanding queue finishes at an idle boundary. The model sets SPIF and the final entry number and clears SPE. Receive RAM has no external sensor input. |
| Missing CPU32 operations | The M68020 backend first reports a line F exception at `$038EDA`. The harness implements the encountered CPU32 table lookup and interpolation forms, including register pairs, signed operands and rounding. It uses the observed A0 at `MOVEC A0,VBR` as a shadow vector base. Unicorn reports RTE to the host, which restores the stacked state. Unexpected exceptions and unsupported forms stop the run. |
| Interrupt timing | QSPI vector 65, periodic vector 66 and TPU channel 7 vector 87 are derived from registers the application wrote. The receive event uses level 1 autovector 25. The host serializes events at idle. A fixed 1:1 timer ratio is a reproducibility choice. The experiment does not measure hardware rates or reproduce interrupt contention. |
| Message port | Fixed status and data reads implement the two ordinary [queue comparisons](readback.md#three-fixed-comparisons). The CPU handles the record, the wait object and all outgoing bytes. Background traffic receives no separately scripted transmit-complete event. |

The [MC68332 user manual](https://www.nxp.com/docs/en/user-guide/MC68332UM.pdf) describes the comparison peripherals in the SIM, QSM and TPU chapters. The [M68000 family programmer's reference](https://www.nxp.com/docs/en/reference-manual/M68000PRM.pdf) covers CPU32 table interpolation and format 0 frames. These are modeling references. The precise derivative on the photographed board remains open.

## Reproduction

With the [private donor and Unicorn 2.1.4](README.md#optional-offline-serial-replay) available, run from the repository root.

```sh
python3 blackbox/replay_reset.py "$BLACKBOX_BIN"
python3 -m unittest discover -s blackbox -v
```

[reset.csv](reset.csv) records one row per new CPU. The two initial `$1802` control writes are checked separately and excluded from frame data. The interrupt counts cover the whole run. Their sum must equal the return count (`rte`). The `tbl` column counts emulated table instructions. The replay compares every row with the saved snapshot and verifies the mapped ROM still matches the input.

## Scope

The emulator services peripheral events at defined CPU boundaries. It executes the donor boot and application instructions, including the worker, scheduler and interrupt returns. The host supplies no diagnostic session, direct handler calls, RAM readiness flags or ROM edits. It observes CPU-side port writes before any physical framing or CRC. The comparison is specific to OS 16263425. The contents of the physical 16250279 are still unverified.
