# Startup semantic review batch 11: REF admission and compare producers

Baseline 3ec635ebf9506da957012ba81fa2f01029981f0c. Batch 10 hygiene and source-fidelity workflows passed. Six scoped modules, 119 distinct rooted starts, six legacy routine and six resident entry mappings. 751B is a fallthrough, not an inventory entry; 77C7/77F7 are two entries in one module. The top-level pcm_reference_irq remains pending until the full run/crank body is admitted.

- 74EA: Factory admission is a JMP FC11, not a host return. Preserve TCNT stack pair, direct RPM word offset, OC1 wrap, two fresh strobe RMWs and latch inhibition. Legacy logical transactions agree under stable bindings.
- 751B: ADC delay is literal ASLD and three MUL instructions with register/CCR effects, not merely a cycle callback. No polling. Live RAM 004F.4 selects run JMP7650 or crank fallthrough7535.
- 77C7: Mirrored arm routines use min delay 6, wrapping TCNT addition, publish armed RAM before acknowledgment and enable. Actual D reload from armed RAM before CPD and again before STD; legacy caches candidate, equivalent only for stable owner values. N-only comparison and actual RTS.
- 7827: Input word is live D, not an implicit global read. Age>23 selects repeat; otherwise hot/warm/cold in literal order. PSHB/PSHA and TSX pass saved word to F550; PULX loads original input word into X, not the entry X. ASLD carry saturates. Legacy scalar agrees under stable bindings.
- 785A: ROM 5B03 bit6 gates observation; counter084E saturates without rewriting FF, compares strictly greater than 4E6F, latches 0019.6 without clearing it on other paths. Legacy scalar agrees; physical fault identity not inferred.
- F550: A supplies gain, X points to big-endian input word. Low-byte product is rounded by MUL carry and ADCA; high-byte product plus saved rounded term supplies D. X restored, Y untouched, stack scratch writes explicit. Legacy scalar agrees for stable nonaliased input.

Recorded BMHM bytes decoded for all spans. The F550 stable, nonaliased scalar derivation was independently swept over all 16,777,216 word/gain pairs; rounded split product equals (word*gain+128)>>8 for every pair. This does not execute ROM or establish stack alias behavior.

Historical REF differential evidence (ref_event_contract.md): 2502 full-handler cases, 143 I/O failure prefixes, 38 direct crank-timer cases, 423 scoped instruction starts, 293 calibration bytes. Not rerun here. These are legacy comparisons with actual ROM under declared fixture premises, not dynamic verification of the new modules. No new physical claims; the existing significant findings PDF remains unchanged. No legacy, BIN or calibration changes.

Next: crank 7535..764F, then decay/running/common 7650..77C6; trace async output 8548 and F4C1 lookup ABI. Keep full REF wrapper pending until joins reviewed.
