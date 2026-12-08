# Startup semantic review batch 7: lag and nested IAC initialization

Baseline main fd4b215dfd8a8f0fd0a21a781f8c3cbd0e3d1048. Batch 6 passed all three push workflows. Seven scoped modules, 209 distinct rooted starts matched against recorded ROM bytes, seven legacy routine and nine resident entry mappings. F420 and F479 included because of their shared or equivalent lag structure; no instruction double-counting.

- F436: F436 uses unsigned borrow; F420 uses signed N xor V. Both save X on stack and share F447 tail. F479 operates directly on caller-supplied X storage, publishing intermediate word before final result in D. Gain read twice on nonnegative path and three times on negative path. Legacy scalar agrees for stable coefficients; preserve distinct entry ABI and actual intermediate write.
  Open scope: dynamic ordered bus and stack/CCR replay, changing coefficient or aliased stack storage, F479 caller joins and IRQ histories
- F459: Byte target in A, gain B, old word X. Preserve signed high-byte delta product, negated gain fractional product, special zero-gain branch, partial stack words, and final ADC carry. Stable scalar equals old+floor(((target*256-old)*gain+128)/256) modulo 65536. X restored; Y unchanged.
  Open scope: dynamic stack/CCR/bus replay, caller aliasing and IRQ histories
- 92A4: Coolant comparison CCR captured by TPA and restored twice by TAP, not two coolant reads. Two banks seeded in literal order, only high bytes and snapshots written. A/C additions independently reread selected calibration, saturate to FF on carry, preserve fractional bytes. Final baseline 50D4 to 02B1.
  Open scope: TAP/IRQ history, raw owner bindings, varying calibration reads and hardware execution
- 92F1: Snapshot growth uses alternate calibrated fallback only on carry; word restore clears fraction only when grown snapshot exceeds old high byte. ROM 4E8F is BITA against live RAM 0008. TPA/TAP preserve one coolant comparison across four unrolled additions; each selected gain read is fresh. Overflow writes fraction FF before high byte only for 02A0 and 02AA integral cells, not snapshots. Legacy stable transaction order largely agrees.
  Open scope: TAP/IRQ interleavings, memory owners and live bus replay
- 93C5: If reset bit 0009.0 set, no control-byte read/write. Otherwise read 000A, retain mask 0C and publish; preserve raw flags and RTS. Legacy matches.
  Open scope: coil state electrical meaning and IRQ histories
- 920E: Clear 0037 mask18 first; reread bit2, only then clear timer 088D and bit2. Conditional 0036.6 set avoids redundant RMW. Always set 004B.7. Legacy named effects agree under stable owner binding; actual reads/CLR and flags restored.
  Open scope: alias binding, IAC physical output and IRQ histories
- 9240: Literal LDX 004C, indexed BSET mask10, RTS. Legacy boot inline update lacks X and machine call effects. Separate resident entry without duplicating boot routine migration.
  Open scope: actual consumer, hardware timing and interrupt histories

Independent scalar comparisons: 2752512 byte-target lag cases, 2949120 unsigned word-target and 2949120 signed word-target cases. Word tests sweep every old word with nine target boundaries and five gain values; byte tests sweep every target/high byte with six fractional and seven gain values. These are arithmetic checks, not ROM or machine-state execution. All listed nested startup call bodies now have scoped representations. Joined reset control flow, caller/alias state, IRQ admission, native execution and independent fidelity certificates remain outstanding. Next: reconcile reset_sequence orchestration with exact call and branch graph, review interrupt vectors/handlers and then build joined startup replay. No legacy source, ROM or calibration changes.
