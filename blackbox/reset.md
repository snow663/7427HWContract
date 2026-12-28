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

## Scope

The emulator services peripheral events at defined CPU boundaries. It executes the donor boot and application instructions, including the worker, scheduler and interrupt returns. The host supplies no diagnostic session, direct handler calls, RAM readiness flags or ROM edits. It observes CPU-side port writes before any physical framing or CRC. The comparison is specific to OS 16263425. The contents of the physical 16250279 are still unverified.
