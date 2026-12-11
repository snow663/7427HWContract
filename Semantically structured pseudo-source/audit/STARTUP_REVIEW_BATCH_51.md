# Batch 51 — Adaptive banks and final scheduler slots

Five modules admit the final 78 instruction starts in the current BMHM
accounting inventory. Existing slot 4, scheduler, ADC and foreground
modules keep their original instruction ownership.

| Factory scope | Reviewed behavior |
|---|---|
| `$B9EE–$BA31` | Consume reset request `$011A.6`, walk the three destination pointers and write `$80` to each of 51 cells. Adjust `$032B` after each cell. |
| `$B99F–$B9ED` | Consume restore request `$011A.7`. Fetch each source pointer at `$BA32` and destination pointer at `$BC65`, then copy 17 bytes per bank with the same checksum rule. |
| `$7AA6–$7AAC` | Call battery acquisition and then the literal RTS at `$CF15`. The battery sample reaches `$0055` before the second call. |
| `$7AB7–$7ABC` | Mask around the auxiliary ADC scan at `$F20D`. Pass mux inputs 7, 6 and 1 in order. After CLI the slot RTS executes before maskable IRQ admission. |
| `$7B52–$7B59` | When refresh request `$0051.2` is still set, set late latch `$0004.2`. A clear request skips the write, preserving the prior latch. |

## Adaptive scheduler and checksum

The slot 4 dispatcher frame is `$7A51`. After common diagnostics at `$C8B1`,
`$7ACA` samples phase bit 4. Phase `$04` executes the coolant/environment
group and preserves both adaptive requests. Phase `$14` calls reset at
`$7ACE` with return `$7AD1`, then restore with return `$7AD4`. The
transmission-temperature group follows before the slot returns to the dispatcher.

With both requests set, the native trace verifies 51 reset writes followed
by 51 restore writes. Each cell store is immediately followed in the
write trace by the checksum store. The test checks the byte formula
`new_checksum = (old_checksum + old_cell - new_cell) & $FF` for every
store, including wrap. The initial checksum can be arbitrary because the
routine preserves the prior checksum offset instead of recomputing from
zero. Both request bits are consumed and unrelated bits remain intact.
Unused requests return before touching the banks. Both loops reread the
RAM counters, terminate the bank loop at equality with 3, and finish each
cell loop when its index reaches or exceeds 17.

The stock source pointers are `$6A81/$6A92/$6AA3`, and all 51 stock
restore bytes are `$80`. Native and C/ROM test fixtures use distinct
source bytes and reorder the source pointers to distinguish restore from
reset. The native replay separately checks both branches and the selected
cell and checksum store PCs with I set. The checksum and old-cell reads
occur before the SEI that encloses the stores. CLI leaves the maskable
interrupt admission delay in effect through the cell-counter increment.

## Significant findings

- **SF-218 — Restore wins when both requests reach slot 4.** The reset
  sequence completes first. The restore sequence reads its pointer table
  and supplies the final contents. Stock neutral restore data can obscure
  the distinction in a readback.
- **SF-219 — The checksum follows each cell replacement.** Each checksum
  delta uses the old and new cell bytes and wraps modulo 256. The loop
  retains the incoming checksum offset.
- **SF-220 — The protected window covers the write pair.** Both routines
  sample the checksum and old cell before SEI. They write the cell and then
  the checksum while masked. Per-cell CLI permits later interrupt admission.
- **SF-221 — Slot 0 uses the return at `$CF15` as a callee.** Its own call
  frame returns to `$7AAC`. The next RTS consumes the scheduler frame.
- **SF-222 — Slot 2 returns before maskable IRQ admission resumes.** The
  scan is masked even when the caller entered unmasked. CLI clears I even
  when the caller entered masked. The ensuing RTS completes the slot return.
- **SF-223 — Slot E only sets the late-refresh latch.** It leaves the
  request intact and preserves the latch even if a later pass sees no request.

## Verification and boundaries

- The native tests execute all 78 new starts through real slot dispatch,
  including both masks at slot 2 entry, set/clear latch paths at slot E,
  and adaptive reset-only, restore-only, dual, and no-request cases.
- The slot 4 legacy C/ROM replay passed 4,191 comparisons, including all
  602 resident starts in its call graph and 1,296 provider failure prefixes.
  The auxiliary acquisition and battery smoke replay passed 2,064 direct
  and seeded profile cases. The foreground C/ROM replay passed 1,035
  comparisons including slot E and foreground completion.
- All 14,523 rooted starts and 44 alternate candidates now have scoped
  instruction ownership. The separate routine/entry ledgers and independent
  full-fidelity verdict still track open work. Native interrupt schedules
  here use controlled inputs and do not establish arbitrary interleavings
  or physical ADC timing.
