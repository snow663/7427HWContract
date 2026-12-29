# Git branch discipline

Use `main` as the sole canonical working branch for cumulative factory
reconstruction, corrections, routine semantic admission, tests and documentation.
Commit coherent verified batches directly to main; retain all existing evidence,
semantic admission gates and frozen legacy source requirements. Use short-lived
branches only for new features or genuine deviations from the established design;
merge reviewed changes and delete the head branch. Archive unique abandoned work
before deleting its ref. See the final policy in
[the consolidation record](docs/audit/BRANCH_CONSOLIDATION_2026-12-06.md).

# Firmware scope

The parent repository is the canonical workspace for the GM 16197427 (7427) and
GM 16147060 (7060) investigations. Similar architecture is a reason to compare
the controllers, not proof that their implementation is interchangeable.

- **Native 7427:** retain the established 7427-local firmware, maps, contracts,
  hardware evidence, tests, and working-state index. Use stock 7427/BMHM
  firmware and target-specific hardware evidence for factory reconstruction.
- **Native 7060:** use [`7060/`](../7060/README.md) for its own firmware, ROM
  identities, maps, hardware contract, calibration definitions, tests and
  physical evidence. Its [KiCad master](../7060/kicad/README.md) is specifically
  for the 16147060 PCB. Previous donor artifacts in the separate 7060
  repository remain historical source evidence until deliberately imported
  with provenance; do not assume those files are already present here.
- **7060-to-7427 port:** keep 7060-derived `$D8` adaptations in
  [`7060-7427-hybrid/`](../7060-7427-hybrid/README.md), with their own image identities, target
  mappings, definitions and validation records.

Keep register addresses, pin maps, ASIC behavior, clocks, interrupt bindings,
ROM layouts, calibration formats, circuit nets and electrical validation
scoped to the actual controller, board revision and firmware identity.
Do not promote a finding from one controller to the other without independent
target evidence. Cross-controller comparisons must identify both sources and
distinguish corroborated behavior from a hypothesis. Generic analysis tools or
algorithms may be shared only when they do not embed target-specific
assumptions; retain target-specific adapters, tests and evidence.

Do not reorganize the established 7427 tree or migrate the historical 7060
repository wholesale without a deliberate, provenance-preserving migration.
The address-register maintenance instructions below apply to 7427 workbooks,
not native 7060 registers.

For stock fuel equivalence, the CPU boundary is the command interface to the
injector ASIC. Verify the computation and publication of the frequency and duty
commands, including pulse width or packet value, cadence selection, and
command-affecting register and state order. Include reference IRQ setup,
vector binding, cause handling, and REF-driven CPU state and command effects.
On the V8, REF marks 90 crank degrees per event. Synchronous delivery uses
that reference cadence according to the mode and bank gates. Asynchronous
delivery uses software packet accumulation and trigger admission. The ASIC
schedules and drives the electrical pulses. Require functional IRQ behavior
and command-affecting order. Treat cycle-exact latency and physical injector
response as board-validation topics.

Use the factory module-absent path as the stock reconstruction baseline.
The reconstructed runtime may bypass optional external execution. Keep the
factory admission, call and return addresses in the ROM audit as evidence
for extension compatibility. Supplied extension bodies are outside stock
reconstruction scope.

# Factory baseline and algorithm changes

Apply the repository-wide [factory baseline and engineering improvement policy](../AGENTS.md#factory-baseline-and-engineering-improvement-policy).
Stock hash-identified BMHM is the native 7427 algorithmic and timing reference;
calibration values are separately controlled inputs, not a substitute for
algorithm verification. Preserve the independent factory-faithful Phase 1
representation and all source/admission gates. Evaluate deliberate replacement
algorithms in a separate derivative against stock behavior, the intended
mathematics, ideal physical predictions and measured results. Require
operation-specific accuracy evidence, deadline compliance and same-or-lower CPU
workload before declaring an improvement. The existing injector-ASIC command
boundary and physical qualification limits remain in force.

# Address-register maintenance

Use the four 7427-local workbooks as address/role references alongside the ROM-backed
contracts. Actual image bytes and reviewed traces take precedence over a label.

- `7427_Address_Register_OEM_BMHM.xlsx` is the preserved OEM BMHM $31 baseline.
  Do not change its roles to match modified firmware.
- `7427_Address_Register_0.3.12.xlsx` is the maintained non-OEM register. Update
  this same file as traces establish new addresses or firmware changes their use.
  Keep the filename stable across later BIN revisions.
- `7427_Write_Register_OEM_BMHM.xlsx` preserves the OEM write roles.
- `7427_Write_Register_0.3.12.xlsx` is the maintained non-OEM write reference.
  Update this same file as writers are traced, removed or repurposed.

The read workbooks have ROM reads, RAM reads and ADC-HW reads tabs. The write
workbooks have RAM writes and Register writes tabs. The OEM columns are Address
and Role. The non-OEM columns are Address, OEM role and Current use:

- Blank Current use: OEM role retained.
- Literal `omitted`: original software role removed. Preserve the row.
- New role text: address reused. Preserve the OEM meaning in column B.

After each trace, add newly established locations and named bit fields to the
appropriate non-OEM tab. Sort by numeric hexadecimal address and bit number,
keep addresses as text, and avoid duplicate rows. For a newly allocated address,
record its established original/reserved role in column B and its new use in C.
Never mark a shared role omitted merely because one consumer was removed.
An omitted hardware role means the firmware use is removed, not the register.

For the write reference, distinguish removed operational roles from remaining
initialization, refresh, explicit cleanup and inactive output commands. A removed
role may still receive generic RAM clearing/refresh; keep it `omitted`. A specific
replacement cleanup or output-off write has its own Current use description.
Read-modify-writes belong in both applicable read and write references. A word
start covers both bytes; preserve separately named byte/bit owners when useful.
The early reset INIT write at $103D is a register write, not ordinary RAM.

The initial write evidence is in
[maps/maintenance/write_registers_evidence.json](maps/maintenance/write_registers_evidence.json).
It records role text, writer instruction addresses, exact image identities and
scope separately from the clean workbook columns. Keep it aligned when editing
the write workbooks. Indexed footprints retain their stated caller/state
qualifications; arbitrary upload pointers, stack frames and external hooks do not
become fixed named destinations by assumption. Record unknown register identities
as unresolved rather than guessing their function.

Keep sheets limited to address and role/use descriptions: no actual bytes,
opcodes or calibration values. Calibration-value changes alone do not alter an
address's role. Keep source-only labels qualified until confirmed by a trace.
Record image identities and supporting trace evidence outside the workbook tabs.
Update the snapshot identity below when the maintained register advances.

Initial snapshots (2026-11-05):

- OEM BMHM SHA-256:
  `6188975246cf0042979f3a1694e3d43a2985a1452e7547a3b9e8a66d10e65004`.
- Non-OEM: `0.3.12_engine_only_spark_idle_revA.bin`, SHA-256:
  `d771e824686d086986ee0bdef37697bfc63274071a13b79fc4ba59746644923e`.
- Each register starts with 682 ROM, 483 RAM and 42 ADC/HW entries. These are
  named data/table starts, bit fields, pointers/vectors and readable hardware
  locations, not a byte-by-byte map or proof of full semantic coverage.
- The write registers added on 2026-11-06 each start with 624 RAM and 82 register
  entries, including named bit fields, qualified indexed destinations and reset
  writes. Their reviewed image identities match the snapshots above.

The Rev A Park/Drive trace and source-only manual-idle reports remain historical
evidence. The maintained non-OEM snapshot now advances to the actual Rev B
candidate, `0.3.12_engine_only_manual_idle_revB.bin`, SHA-256:
`e75fa886318f477c3c95001740ded92f5b2f40692a3aa82b67d4249cf943fdb1`.
See [the release trace](docs/investigations/MANUAL_IDLE_REVB_RELEASE.md).
The single controller, idle-approach deceleration-spark gate and cold-idle
base-table changes are implemented in that image. It is a software-validated
development candidate, not a truck-validated calibration. Preserve the original
Rev A BIN/XDF as a separate rollback pair and leave both OEM books unchanged.
The proposed map remains a historical design document; the maintained books
and new image trace govern actual addresses. Retained shared reads and explicit
cleanup writes must not be confused with removed operational roles.

Maintain the image-specific [custom XDFs](definitions/README.md) with their corresponding
program layouts. The development definition is not valid on Rev A. A change to
the manual-idle source/layout requires review of its calibration mapping and
the definition identity contract; regenerate with `tools/build_custom_xdf.py`
and run its verifier/tests. Keep the uploaded source XDF attribution and the
preserved compressed source unchanged. Do not expose new executable bytes as
tuning parameters, or invent enable switches for code without one.

For custom-ROM tuning simplifications, follow the ordered
[trajectory and active checkpoint](docs/WORKING_STATE.md#tuning-simplification-trajectory).
Keep one step active and update its status, PR/image evidence, remaining
validation and next action before advancing. Preserve queued work across turns;
the separate factory-equivalence milestones do not imply custom-ROM completion.

The current first step is TS00: truck testing and fine-tuning of the released
Rev B change. Later structural/behavior changes remain queued until that
validation checkpoint is closed. A label audit does not authorize a new BIN.

The Rev B read extraction adds `$300B` (CFORC RMW operand) and `$3066`
(board bit-update read; physical role unresolved) to the maintained ADC-HW
read tab, now 44 entries. Prior values and both OEM books remain preserved.
See [the read-resource guide](docs/investigations/REVB_READ_RESOURCES.md) and
[maps/maintenance/revb_reads/REGISTER_UPDATES.json](maps/maintenance/revb_reads/REGISTER_UPDATES.json)
for exact workbook identities and read-PC evidence. This is a reference update,
not a new firmware revision or advancement beyond TS00.

The subsequent [Rev B read/write audit](docs/investigations/REVB_READ_WRITE_AUDIT.md)
corrects the shared `$004C/$004D` and constructed BARO `$02F3` Current use fields,
clarifies the `$088B` write,
and adds cause/barometric-diagnostic locations plus the qualified `$0F00` write.
The maintained read RAM tab has 497 entries; write RAM/register tabs have
638/83 entries. `maps/maintenance/revb_rw_audit/REGISTER_UPDATES.json` records
this later reference snapshot; earlier update journals remain historical.
The complete rooted write-site audit is separate from named register coverage.
Simulator-resource corrections and cleanup candidates remain pending; TS00 is
still first. No new BIN or simulator behavior is introduced by this audit.

The [missing-role follow-up](docs/investigations/REVB_MISSING_WRITE_ROLES.md)
names all 92 prior unmatched writer sites and adds 86 RAM entries per maintained
book. Current RAM counts are 583 read and 724 write (83 register writes).
`maps/maintenance/revb_write_roles/REGISTER_UPDATES.json` chains to the previous
audit journal. Keep stack-local EST/lag words and descriptor-selected serial
staging as site roles, not invented absolute variables. Legacy recovery slots
A/B have a counter/clear role but no proved monitor number. The empty current
broadcast schedule does not imply requested ALDL replies are disabled.
