# Repository scope and branch discipline

The four root directories are controller workstreams, not interchangeable
implementations.

- [`7060/`](7060/README.md): native GM 16147060 firmware, hardware, evidence,
  maps, definitions, tests and KiCad project.
- [`7427/`](7427/README.md): native GM 16197427 work. Follow
  [`7427/AGENTS.md`](7427/AGENTS.md) for factory-reconstruction requirements,
  frozen sources, register maintenance and tuning.
- [`7060-7427-hybrid/`](7060-7427-hybrid/README.md): BAMW/$D8 adaptations on
  7427 hardware, cross-controller comparison evidence and ROMFlow Studio.
- [`blackbox/`](blackbox/README.md): Black Box controller-specific work.

Root files are limited to the repository index, these governing instructions,
Git ignore rules and repository-wide GitHub Actions infrastructure.
Use `main` as the canonical working branch. Use short-lived branches for
new features or substantial reorganizations; merge only reviewed/verified
changes and retain history. Preserve existing evidence, source fidelity,
semantic admission and physical validation gates. Do not force-push or
discard original evidence.

Keep hardware mappings, pinouts, ASIC behavior, ROM identities, firmware code,
interrupts, register ownership, calibration definitions and tests scoped to
the target and board revision. Shared architecture is a basis for comparison,
never evidence of equivalence. The hybrid directory is not authority for
native 7060 or native 7427 behavior. Explicitly label source and destination
identities, verified mappings, and unresolved hypotheses. ROMFlow's profiles
are target-specific and its generic decoder is not a hardware contract.

Do not move historical evidence from the separate 7060 repository wholesale
without checking provenance and redistribution; its prior commit history
remains a reference until deliberately imported. Preserve historical
commit-pinned links.

# Factory baseline and engineering improvement policy

The immutable, hash-identified factory ROM is the minimum behavioral and
execution reference for every algorithmic firmware change. The engineering
objective is to improve the original controller's physical accuracy,
stability, response and robustness at the same or lower CPU workload on the
same hardware. This policy applies independently to each controller. Where
factory ROM or hardware evidence is incomplete, explicitly mark the
comparison incomplete rather than borrowing another target's baseline.

## Separate reconstruction, calibration and algorithm development

- Preserve a factory-faithful reconstruction and its existing evidence and
  admission gates; do not alter the frozen source to accommodate an enhanced
  algorithm. Establish and maintain the original behavior, including
  transmission and other applicable factory functions.
- Calibration-only changes are parameter changes, not proof of a better
  algorithm. Record the exact calibration identities separately. Do not
  attribute differences caused by changed calibration inputs to a code change.
- Algorithm substitutions may use different mathematics, intermediate state,
  data representations, table formats and instruction sequences. Compare
  equivalent semantic calibration parameters and controlled input histories,
  including calibration sweeps and operating-state transitions. Where
  calibrations cannot be mapped, disclose the limitation and do not assert
  equivalence for that domain.
- For the hybrid, identify both the origin ROM and destination 7427 hardware;
  compare the donor algorithm against its factory reference and independently
  verify destination timing, signals and command semantics.

## Acceptance and evaluation

For each proposed algorithm change, declare its physical objective, applicable
operating/calibration domain, expected differences from the factory baseline,
and operation-specific output and timing acceptance criteria **before** testing.
Use the original factory ROM as an executable comparator, with independent
state, matching stimuli and a defined relation between checkpoints. Compare
final commands and their cadence, observable mode/diagnostic decisions, retained
state affecting later outputs, failure/interrupt behavior and event deadlines
across persistent operating histories. Require exact comparisons for
discontinuous decisions and factory reconstruction where justified; use
explicitly justified tolerances for genuinely interchangeable numerical or
physical outputs. A tolerance must not hide a mode change, cumulative drift,
missed deadline or unreviewed deviation.

Record distinct reference identities and quantitative comparisons for:

1. Factory ROM execution — what the original implementation achieves.
2. Intended mathematical model — what the candidate is designed to achieve.
3. Ideal physical model — a separately stated prediction with assumptions.
4. Real-world observations — independently measured responses, with
   instrumentation uncertainty, operating conditions and provenance.

Report signed/absolute error, bias, repeatability, resolution and stability
where relevant; use worst-case and distributional errors as well as averages.
Compare CPU workload, execution costs and deadline margins at the same relevant
clock and workload, including interrupt/scheduler contention. Track RAM, stack
and ROM footprint. An observed cycle maximum is not a worst-case execution-time
proof. Do not accept a CPU-workload increase or missed deadline as an improvement;
record and review any unresolved tradeoff rather than declaring success.

Every algorithmic change must demonstrate no unintentional regression against
the factory baseline within its declared domain, or explicitly document and
justify an intentional behavioral correction with evidence of improvement
against the intended/ideal/physical reference and same-or-lower CPU workload.
Keep differential traces, counterexamples, calibration maps and exact image
identities reproducible. Passing a few test cases, a code census, calibration
retuning, or an unqualified simulation is not a whole-firmware certificate.
Unknown physical or external-module effects remain unverified. A validated
improvement does not retroactively change the factory reference.
