# Startup semantic review batch 1 — 2026-12-03

Canonical merged baseline 87c049700f2bd2fcbd7de8f303ccd6825afecadb.
10 new scoped-reviewed modules; 198 distinct rooted instruction
starts directly matched to recorded ROM bytes; 15 legacy routine mappings;
4 resident entry migrations. F564 unchanged. No full semantic
certificate claimed.

| Module | Starts | Finding |
|---|---:|---|
| 7100 | 19 | Legacy reset-entry delegates to a host task. Factory explicitly sets SP, relocates register base and performs ordered OPTION/TMSK2/OPT2/BPROT operations; CC7C call and port/board stores follow. No invented whole-CCR software reset. |
| CC7C | 34 | Legacy 20 ordered register stores match with X=3000; first 17 writes are relative to incoming X, last 3 absolute. Preserve repeated immediate load, A/CCR and RTS effects. |
| F3ED | 1 | F3ED is literal RTS. Host delay approximates JSR/RTS but loses stack effects. No invented timer routine. |
| 712B | 23 | Live ROM[400B].0 selects B93A/B91A; legacy precomputed word abstracts that read. Two literal F3ED delays omitted from reset_outputs; retain ordered readback, SCI word read and 29 word stores. |
| F2FD | 21 | Legacy count-aligned byte prefix and low-byte block wrap correct. CLR performs operand read before write; legacy write-only shortcut omits that effect. Exact register/CCR state and zero block count executing 256 iterations preserved. |
| 7164 | 14 | Three exact RAM clear calls then serial byte loop. Legacy ranges correct; restore CLR read-before-write, X/CCR and call effects. 03FF excluded. |
| 718A | 23 | Diagnostic window latches 0050.3 before later gates; persists if later gate fails. Raw reads/ordering, CLR operand read and tail JMP7459 replace host boundary. Calls preserve actual machine context. |
| 7459 | 7 | Factory +8 literal rather than tunable first_compare_counts. Acknowledge TFLG1 before TCNT word read, add16 wrap, TOC3 store, TMSK1 A0 enable. No invented C return. |
| 746C | 47 | Legacy per-block refresh and watermark logic largely correct. CLR029B byte operand read, retained X across CLI, second saved-watermark read and WAI frame/wake/branch explicit. Mask per block, not whole loop. |
| 74D3 | 9 | Legacy ordered board words, delays and gear byte agree; explicit D/A/B, CCR and JSR/RTS stack semantics restored. |

7100 remains pending_review as an entire resident entry: 71C3..7458 is
not yet migrated. Host reset_sequence remains pending. Named RAM aliases,
downstream callees, interrupt histories and timed hardware semantics
remain open. Evidence here is static ROM-byte/instruction review and
legacy comparison, not a new dynamic ROM replay.

No legacy C, ROM, calibration, or target build changes. Admission records
bind each module and evidence blob. Next: 71C3..7392 configuration,
retained/adaptive validation and fault bookkeeping; then 7393..7458
controller/serial seeds and their callees.
