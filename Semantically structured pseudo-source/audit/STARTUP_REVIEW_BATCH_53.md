# Batch 53 — Legacy routine reconciliation

Reviewed all 24 outstanding legacy routine rows against the recorded BMHM
image, the admitted semantic modules, and the host C/ROM replays. Eleven rows
have sufficient evidence for scoped migration. Thirteen have a specific target
or behavioral gap. All resident entries and instruction starts already have
scoped review. This batch adds no instruction ownership.

## Reset and REF

`pcm_reset_sequence` ends the ordinary host path at `pcm_reset_timers` and
returns a factory-boundary status on factory admission. The kernel contract
covers the ordinary startup sequence and timer arm and exercises that factory
split. The native Batch 52 replay follows the actual ROM from `$7100` through
WAI and the first REF and TOC3 wakeups. Closing the C orchestration requires
running the target reset prelude, C initialization, normal and factory timer
arm, foreground WAI and real vector returns as a joined target artifact.

`pcm_reference_irq` delegates the ordinary and factory paths to the correct
bodies based on the captured mode. The C/ROM replay enters through vector
`$FFF2`, compares ordinary state and ordered I/O including the ADC gap, and
checks the factory cause/acknowledgment exit. It checks the native ROM frame
on return and excludes native stack bytes from comparison to host C. This
supports scoped migration of the C body dispatch. Hardware frame delivery,
RTI and instruction effects in the target ADC gap remain target contracts.

## Scoped routine migrations

| Legacy routine | Factory context | Scope of the supporting evidence |
|---|---|---|
| `pcm_reference_irq` | `$FFF2 → $74EA`, factory `$FC11` | Ordinary REF and factory entry/leaf comparisons verify dispatch, cause and acknowledge order, and failure propagation. |
| `pcm_watchdog_service` | `$79E7–$79ED` | Scheduler ROM and C kernel contract verify the special odd group and the ordered `$AA/$55` service at `$303A`. The callback's failure stops subsequent publication. |
| `pcm_transmission_input_prefix` | `$AE85–$AE9C` | Scoped to the resident opt-in with a coherent memory provider. The producer replay runs all eight callees through the `$AE9D` boundary. The supplied-task route retains its provider contract. |
| `pcm_serial_service_poll` | `$AE9D–$AEA3` | The service C/ROM replay verifies that `$F781` completes before `$F64E` and that a failed idle operation suppresses service. |
| `pcm_serial_memory_read8` | `$F86E` | Descriptor and payload reads in the replay use canonical owned bytes or the byte provider. |
| `pcm_serial_memory_read16` | `$F86E` | Scoped to tested complete-owned words and descriptor reads through the word provider. Mixed owned/provider word boundaries depend on a coherent provider and its named-owner binding. |
| `pcm_serial_memory_write8` | `$F96B` | Receive, payload, and boot clear replays verify updates to canonical serial RAM and provider writes to foreign addresses. The boot clear preserves `$03FF`. |
| `pcm_fuel_ram_owner_read8` | `$7D4B` | The opt-in fuel owner tests cover provider residual bits, shared flag aliases and fresh reads in joined fuel cases. |
| `pcm_fuel_ram_owner_write8` | `$7D4B` | The opt-in tests cover masked field updates and byte views of the named words. A failed provider write leaves owner state unchanged. |
| `pcm_fuel_ram_owner_read16` | `$7D4B` | The joined fuel cases and alias tests cover the scoped big-endian named words, including the entry counter and delivered-pulse aliases. |
| `pcm_fuel_ram_owner_write16` | `$7D4B` | The scoped address-provider tests cover word updates, split-byte views and success-only publication. |

## Remaining legacy gaps

| Legacy routine | Gap and closure evidence needed |
|---|---|
| `pcm_reset_sequence` | Run the target startup artifact through the reset prelude, both timer-arm paths, WAI and vector returns. The host contract returns before this continuation. |
| `pcm_delay_cycles` | Measure the bound target primitive at the requested E-cycle intervals and verify the adjacent bus events. REF's native 33-cycle path also has instruction-level register and CCR effects. |
| `pcm_mask_irq` | Prove the target binding's mask transitions and pending IRQ admission after the actual next instruction at `CLI` sites. The C callback expresses a Boolean assignment. |
| `pcm_read8` | Demonstrate target address decoding, live byte reads, and coherent provider/owner bits at overlapping windows. |
| `pcm_read16` | Demonstrate target word width and ordering, alignment and boundary behavior, and the provider/owner merge for partial words. |
| `pcm_update8` | Demonstrate target read/modify/write behavior for side-effecting registers and correct caller-supplied masking at preemptible sites. |
| `pcm_write8` | Demonstrate committed target byte transactions and coherent named-state publication across reset, interrupt, and peripheral owners. |
| `pcm_write16` | Demonstrate target word-latch behavior and the relationship between the physical write pair and software owner commit. A single host callback verifies the logical word contract. |
| `pcm_run_task` | Bind or discharge the remaining supplied tasks at their call sites and verify required state, ordering, and return effects. The host contract can report an unresolved task. |
| `pcm_transmission_input` | Compare one continuous C/ROM `$AE85 → $F781 → $F64E` call with the real resident prefix enabled and shared state retained. The producer replay ends at `$AE9D`. The service differential uses a supplied prefix fixture. |
| `pcm_pressure_tcc` | Close the main-pressure discrepancy and verify the scheduled wrapper with its production-selected resident implementation and a coherent provider. |
| `pcm_tcc_non_electronic` | The alternate helper retains an earlier `$0089.5` sample. Stock rereads before the lower-speed selector and again before the curve/RPM selector. Stable-state agreement is verified. Changing-lock behavior requires the live reads observed at `$AE0C/$AE1F`. |
| `pcm_resident_pressure_main` | Correct `$B845` overflow repair. At switch scalar `$80`, factory floors the repaired negative result to zero while legacy saturates to positive 127. The pressure cap can hide the differing `$00DF/$00E0` headroom. |

## Replay results

- REF and factory routing: 2,502 full REF cases, 143 I/O failure prefixes,
  38 timer-entry cases and 8,267 interrupt-leaf comparisons.
- Serial: 44,799 SCI/session/boot comparisons and 14,126 service comparisons
  from the focused suites, including descriptor and expiry histories.
- Fuel: 3,096 full-entry C/ROM cases and the named RAM owner contract tests.
- The live transmission divergences remain recorded in Batches 46 and 48.
  The pressure replay passed 4,618 comparisons plus its separate mismatch
  witness. The alternate TCC helper matched 13,960 stable-state profiles.
  The target execution lifecycle host contract verifies the explicit boundary
  statuses. Scoped review counts do not establish independent whole-image
  equivalence.
