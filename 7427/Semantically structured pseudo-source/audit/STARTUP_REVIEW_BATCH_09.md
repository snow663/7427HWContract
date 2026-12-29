# Startup semantic review batch 9: exception, reset and fallback leaves

Baseline 2800cbcc519f6ac69158e5296dd3b2caf3672b1a. Batch 8 source fidelity and hygiene workflows passed. Six scoped modules, 29 distinct rooted instruction starts across FC04..FC44, ten legacy routines and nine resident inventory entries. FC11 is a tail reached from 74EE, not a separate resident inventory row. FC44 is shared by the overflow tail and SPI vector; count once.

- FC04: Three cause RMWs preserve unrelated bits and set NZV; each then executes its own literal BRA self-loop, not a host return or direct reset.
- FC09: Cause write precedes real PULA/ORAA/PSHA; SP wraps, A and NZV change temporarily, saved CCR is written back and RTI restores complete frame with X-mask rule. Legacy logical byte edit agrees only with a valid supplied frame.
- FC11: Factory REF tail JMP74EE reaches cause RMW, A=01 and TFLG1 write01, then literal RTI. No fuel work, no invented TFLG1 read; acknowledgment is IC3 bit only.
- FC1F: COP and external reset set distinct retained cause bits and join at FC2C JMP7100 without a JSR frame. CPU reset state is supplied by hardware, not fabricated here.
- FC2F: Five vector aliases share literal TMSK1=A0 then TFLG1=5F; no TFLG2 or invented source-specific acknowledgment. A/flags and RTI explicit.
- FC3A: Three overflow/accumulator aliases write TMSK2=03 then TFLG2=FF and fall through to FC44; SPI vector enters that same RTI directly. No status/data read on SPI.

Evidence: byte sequence decoded directly from recorded BMHM global ROM evidence, with exact 29 starts from FC04 through FC44 and no gaps/overlaps. Existing interrupt_leaves_contract.md and compare_interrupt_leaves_rom.py retain 8,267 historical C/ROM comparisons, covering 22 starts; the seven excluded terminal loops and RTI endpoints are now represented as actual machine transfers, not newly dynamically certified. Prior cases were not rerun in this pass. Existing reference also documents factory REF and retained reset cause joins. No new physical hardware interpretation is asserted; the findings above reconcile known leaf behavior with the new machine-state notation, not new SF discoveries. The significant findings register/PDF remain unchanged.

The new tree preserves shared FC2C and FC44 ownership, cause RMWs, intermediate A/CCR/SP effects, and ordered register writes. The legacy C implementations and their tests are retained unchanged. No source-fidelity review units claimed, no BIN changes.

Next: reset-to-WAI joined replay including real FC29/FC1F entry, factory branch, normal/retained alternatives and a returning interrupt. Review OC1/TOC4/TOC5 handlers and the ordinary REF branch; physical admission and frame history remain open.
