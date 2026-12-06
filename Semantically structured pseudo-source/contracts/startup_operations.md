# Startup machine operations

- clear8 returns zero; N=V=C=0, Z=1, H preserved.
- clear_memory8(a) reads the CLR operand then writes zero; same flags.
- inc16_z(v) increments modulo 65536, changing only Z.
- dec8(v) decrements modulo 256; N/Z/V updated (V if old 80), C preserved.
- lsrd(v) shifts D right, C=old bit0, N=0, Z from result, V=N xor C.
- call_resident(entry,return_pc) represents actual JSR: push exact return
  PC low then high, enter target, resume only if actual execution returns.
  No host error branch or implicit register preservation.
- cli_with_admission_rule clears I; the following instruction executes
  before maskable IRQ admission per existing manual-derived CPU contract.
- wai_prestack_and_wait(resume_pc) represents literal WAI: pre-stack full
  frame including resume PC, wait for permitted interrupt, no second
  frame for wake; actual RTI or other control transfer resumes execution.
- for_each_in_order describes literal unrolled instruction sequences,
  not additional CPU loops. Grouped operations retain their original
  instruction boundaries in the PC/byte anchors. Addresses wrap to u16.

Unmentioned flags unchanged. Reset hardware supplies initial CCR; LDS
does not invent a software CCR reset. Device qualification is separate.
Evidence: existing tests/audit/test_hc11_isa.py and factory instruction
and ROM byte maps. This is not an independent ISA certificate.
