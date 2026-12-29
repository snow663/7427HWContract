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
