# Startup semantic review batch 10: OC1, OC4 and OC5

Baseline bd7910da78053ad74313e9191b295b7196439450. Batch 9 source-fidelity and hygiene workflows passed. Three scoped modules, 114 distinct original instruction starts, three legacy routines and three resident entries.

- 7875: Legacy shared output_timer_irq agrees under stable owner binding. Restore literal X/A/B/D/CCR operations, flag-gated shared reservoir reads, separate ADDD and ASLD saturation, wrapping timer offset, conditional deadline reload and actual RTI. PORTA-clear path leaves TMSK1 and reservoir untouched. No invented calls or interrupt unmasking.
- 78D9: Legacy shared output_timer_irq agrees under stable owner binding. Restore literal X/A/B/D/CCR operations, flag-gated shared reservoir reads, separate ADDD and ASLD saturation, wrapping timer offset, conditional deadline reload and actual RTI. PORTA-clear path leaves TMSK1 and reservoir untouched. No invented calls or interrupt unmasking.
- CE7C: Legacy scalar and ordered hardware effects agree under stable state and calibration binding. Actual sample uses PSHB/PSHA and PULX; TSTA clips any nonzero delta high byte. Baseline STX precedes floor gate. RPM is reread for bias, and first carry bypasses old accumulator read. Explicit A/B/X, stack, CCR and RTI.

The 80 OC4/5 starts exactly match the stored validation PC list; both handlers are 100 contiguous bytes, with corresponding instruction boundaries offset by 0x64. All relative branch destinations in the three reviewed spans resolve within their respective bodies. OC1 has 34 starts. All anchors were decoded directly from recorded BMHM bytes. No new dynamic execution claimed.

OC4/5 have no factory JSR dependency. Their dependencies are shared RAM producers and physical timer state: 0250 pulse, 023A reservoir, 0046.0 consumption, 0821/0823 armed and 0825/0827 extended. Stock BMHM calibration disables the individual compare enable paths as documented in FACTORY_OUTPUT_TIMER_IMPLEMENTATION.md; representing the vectors does not imply they fire in stock ordinary TBI operation. Counter-driven physical timing and REF/packet producer-to-consumer joins remain open.

Historical comparison results preserved, not rerun here: OC4/5 3068 cases, 6626 factory entries, 6569 architectural RTI restorations, 57 provider failure prefixes, all 80 starts and 28 conditional edges. OC1 261632 numeric cases, 16 failure cases, 1280 REF-to-OC1 pairs, all 34 starts and 128 ROM table bytes. These compare legacy C with factory execution under declared fixtures, not the new notation or a native HC11 build.

This is scoped migration of previously documented behavior, not a new physical finding. The significant findings register/PDF is not revised. No firmware, calibration or legacy tree change. No full independent fidelity certificates claimed.

Next: decompose ordinary REF at 74EA through 77C6, including crank versus run, 77C7/77F7 compare producers, 7827 crank multiplier and 785A alternate-reference bookkeeping. Maintain live bus reads, shared RAM, call/return anchors and interrupt admission; do not copy the legacy top-level host wrapper as factory code.
