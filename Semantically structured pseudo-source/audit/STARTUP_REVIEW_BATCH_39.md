# Batch 39 — Serial lifetime and the scheduled service tail

Baseline `855efd8`. This batch adds 231 instruction starts across eight modules. It covers the $F781 lifetime task, all five $F64E service stages, and both diagnostic clears they invoke. The $AE85 dispatcher, BLM reset $F280, retained checksum $F326 and delay return $F3ED retain their existing module ownership.

| Factory scope | Reviewed behavior |
|---|---|
| $AE9D–$AEA3 | Call $F781, immediately call $F64E, and return. The two helper calls have separate native frames. |
| $F781–$F7E9 | Test idle age, apply the masked expiry stores, and resume interrupt admission before the active duration or inactive cooldown branch. Preserve the literal wrap and comparisons. |
| $F64E–$F674 | Publish $0130 before sampling and writing the independent $0131 inputs. |
| $F677–$F736 | Qualify transmission and engine service separately. Decode transmission gear from matching mask/value bits, preserve individual service output stores, and process the engine BLM edge. |
| $F739–$F780 | Consume engine and transmission clear edges in order. Set each latch after its native clear returns, then perform engine cleanup. |
| $F333–$F376 and $F380–$F3DA | Preserve separate keep-mask reads, selected flags and counter footprints, and the checksum refresh shared by both routines. |

## Significant findings

- **SF-154.** When $F781 expires a session, it clears $0045.7 while the old engine-active flag and held engine-clear payload still exist. The immediately following $F64E can call $F333 again, then clean up the service. The cleared engine selector keeps BLM reset from repeating.
- **SF-155.** A receive age of $FF wraps in A and goes directly to expiry. It skips the store at $F78C and leaves the age byte at $FF. An age of $C7 instead stores $C8 before expiring.
- **SF-156.** At the stock duration edge, $FFFE increments to $FFFF and writes cooldown one. In the directed joined pass the engine BLM action can run before cleanup, while the idle transmission request remains pending. The next inactive poll clears duration/cooldown through the stock $0000 threshold and the same tail then admits the retained transmission selector.
- **SF-157.** Status $0130 is visible before the second group is sampled. An injected change to $0093 after the first publication is reflected only in the later $0131 store. The witness issues $FB then $DF at the exact store instructions.
- **SF-158.** The engine and transmission clears have different counter footprints. In the directed fixture the engine clear resets $0817/$021C/$081C, while the transmission clear resets $0182–$0185. Both retain the tested $0025/$002E holes and recompute $0015.

## Verification

The service C/ROM differential passed 80,142 cases. It covers status bytes, keep masks, retained requests, transmission mask/value combinations, duration boundaries, selected accepted and rejected packets, and failed-provider access prefixes. Its replay reached all 231 new instruction starts. Five native witnesses verify the consecutive scheduler calls, timeout wrap, duration/cooldown transition, fresh status sampling and distinct clear footprints.

Physical SCI timing, peripheral transactions under arbitrary nested interrupts and the standalone SCI interrupt/parser bodies remain outside this batch's admission.

**Checkpoint.** Trace the resident SCI handler $F7EA and the receive, transmit and checksum continuations covered by the same serial replay.
