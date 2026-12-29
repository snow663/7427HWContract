# Batch 21 — Scheduled spark producer and diagnostic joins

Baseline aff3eada9cdac9d8a9ea20b65138399a25228e5c; all three batch20 workflows passed. 200 new rooted starts, seven routine and six resident entry mappings. C9F7/CA6B, shared CB14 and ADC helpers were already scoped; not counted twice.

- CB15: Diagnostic prefix executes even when AC feature disabled. Literal SEI, clear0050 mask18, classify082F at 28/64 hex, then CLI. Timers have distinct strict/equality and wrap behavior; retained mirror controls separate thresholds. Native jumps share reload and guard paths.
- CE10: Full phase byte must equal06. Old activity sampled before fault gate; fault decrements with zero floor but leaves latches. Decreasing load qualifies regardless of increase limit. Low threshold tested before high; first observation rescales retained activity, middle band clears both latches without stores.
- CEBB: Phase bit4 skips decay but transfers to CEDB diagnostic. Rounded decrement uses NEGA, zero maps to FF, adds fresh020C, carry admits result else clears; minimum decrement one.
- CEDB: Diagnostic option gates external mux0, literal SEI/CLI around ADCTL01 conversion; ADR4 read even on timeout. Inclusive valid bounds clear fault and count; old count strictly above delay latches fault without increment. Out-of-range count increments as byte, can wrap.
- 7B14: Native JSR CB15 before CE10; first call may change diagnostic state before learning's phase and fault samples. RTS uses caller frame.
- 7B1B: Five native calls C514/F5DC/9E99/CA6B/ACA7 in order; probe can alter profiling flag. Only CA6B callee currently scoped; other four targets explicit pending review, not external or no-op.
- 7B2B: Single JSR CEBB; decay falls through to sensor body and shared RTS CF15. No second native diagnostic call.

Static checks: 66 direct branch/jump edges, 11 direct JSR sites. All branch destinations and continuations admitted. Four 7B1B resident targets still pending; their instructions exist, not external code. CEBB falls through to CEDB, shared CF15 RTS, no second native call. Slot6 diagnostic classification precedes learner, slot7 scheduled gains precede future consumer (not a guaranteed immediate consumer), slot8 decay precedes diagnostic. Full phase06 and phase bit4 gates retained, not inferred from slot alone.

New scalar test: 16777216 rate/old/fresh byte triples, NEG/add-carry decay matched max(0,fresh-max(1,round(rate*old/256))) for every case. Historical adaptive/knock/slot7 comparisons preserved, not rerun. No new full certificates or frozen legacy/BIN changes.

Producer/consumer ownership:
- 0841,0843,0844: CA6B scheduled gains -> A77A/AA81. 0842: CA4C -> AA33.
- 01FA and0041.1: CA6B -> A81E; disabled path zeros magnitude, retains sign. 01FC: CAB4 -> A7D7.
- 0209/020A: CE10 -> A77A; 020C: AA81/CEBB -> CE10; 020D: CE7C -> AA81.
- 0019.4: CEDB -> AA81/CAB4/CE10. 0050.4: CB15 -> AA33. 0050.3: CB15 diagnostic warm indication.
- 01C2: A700 older load history -> CE10; separate from immediate01C1. 0086.6 may be changed by F5DC external probe; no supplied ABI inferred.

Remaining slot7 targets:
- 7B1B -> C514 -> 7B1E
- 7B1E -> F5DC -> 7B21
- 7B21 -> 9E99 -> 7B24
- 7B27 -> ACA7 -> 7B2A

Next: close C514/F5DC/ACA7 and background IAC9E99, then scheduler root and broader fuel controllers. No wrapper runtime equivalence inferred.
