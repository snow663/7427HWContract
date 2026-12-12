# Batch 54 — Stock transmission behavior and target gates

Four legacy inventory rows advance to scoped migration. The two corrected
routines are built from the preserved baseline plus
`runtime/stock-transmission.patch`. Their ledger status describes the reviewed
replacement path. It does not claim the earlier divergences disappeared from
the frozen C.

| Entry | Scoped result |
|---|---|
| `pcm_resident_pressure_main`, `$B587` | At `$B845`, compute the wrapped difference. When the signed overflow flag is set, select `$7F` plus unsigned borrow and apply the subsequent negative floor. All 256 switch scalars in the directed fixture now agree on pressure and both headroom writes. |
| `pcm_pressure_tcc`, `$B56B` | The resident opt-in reaches the corrected group. Its enabled profile and all three high-bit disable settings match the native group. The default supplied-task path still needs its provider. |
| `pcm_tcc_non_electronic`, `$ADAA` | Read `$0089.5` again at lower-speed selection and again at curve/RPM selection. The live fixture presents clear, set, clear; the corrected C follows the native mixed selection and retains zero in the delay byte. Existing stable-state cases also pass. |
| `pcm_transmission_input`, `$AE85` | One uninterrupted C call with the resident opt-in enabled now runs the eight producers, expiry, and status/service. Across 64 profiles, compare RAM through `$08FF` with the native stack excluded and compare the SCI control writes. This covers unaddressed, both addressed sessions, overlap, age rollover, and late expiry. |

The corrected pressure main passes 256 scalar profiles plus the existing 4,618
pipeline cases. All four pressure-wrapper profiles matched. The nonelectronic
helper passed 13,960 stable-state comparisons and the directed live-lock
change. The full AE85 test includes expiry and both status bytes in the
same run. The native assembly source and host bus tests cover their existing
contracts separately.

## Target-dependent closure

The linked-C compiler admission probe stops at the missing
`m6811-elf-gcc` tool. The host bus check and the ASM11 startup and IRQ gateway
source checks pass. No linked C target artifact or physical board witness is
available for this batch. These nine rows retain their existing pending
status, with the following verification required.

| Remaining routines | Required verification |
|---|---|
| `pcm_reset_sequence` | Run the linked replacement reset, C init, timer arm and foreground WAI with actual target vectors and verify WAI/RTI frame delivery. The factory ROM replay covers the corresponding native sequence. |
| `pcm_delay_cycles`, `pcm_mask_irq` | Bind native timing and mask primitives. Verify the REF delay at the adjacent bus events and the instruction following CLI with a pending IRQ. |
| `pcm_read8`, `pcm_read16`, `pcm_update8`, `pcm_write8`, `pcm_write16` | Verify real target byte/word ordering, device latches, effects of read/modify/write, interrupt admission and coherent owner publication. The logical provider and host bus tests verify callback behavior. |
| `pcm_run_task` | Bind remaining supplied calls in the target path or bypass optional extension execution on the stock module-absent route. Verify the required state and return effects at the actual call sites. |

The migration ledger is now 456/465 legacy routine rows and 253/253 resident
entries. All 14,567 instruction starts retain scoped review. Independent
whole-image equivalence still requires its own source-fidelity evidence.
