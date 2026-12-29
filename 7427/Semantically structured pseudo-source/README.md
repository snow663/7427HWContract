# Semantically structured pseudo-source

Parallel reconstruction of GM 16197427 BMHM $31 firmware. The objective is
**semantic accuracy, organization and correction**, not compilation into
replacement firmware. The existing [pseudo-source](../pseudo-source/) remains
intact as reference evidence. Factory ROM instructions outrank legacy code,
HAC labels and inferred engineering intent.

Baseline: 5cafa1e4d918be684edd287ba90deb00427e4dec
Legacy pseudo-source tree: 384f06f701f31720f50558b37a638b8a321659c3
Factory ROM SHA-256: 6188975246cf0042979f3a1694e3d43a2985a1452e7547a3b9e8a66d10e65004

## Organization

| Location | Role |
|---|---|
| modules/ | Corrected C-like pseudo-source by subsystem |
| contracts/ | Common machine-state, memory ownership and external boundaries |
| audit/ | Migration inventories and correction records |
| module_index.csv | Actual new-tree modules, scope and evidence status |
| tools/ | Structure and provenance checks, not a compiler |

Initially organized by existing functional group to keep migration traceable.
Reorganize according to actual control/data flow, not merely existing filenames.
All factory systems, including transmission, emissions and manufacturing
modes, remain in scope. Shared tails and aliases must be mapped explicitly.

Fuel reviews establish the CPU's frequency and duty decisions, command values,
and register publication order at the injector ASIC. Verify REF interrupt
setup, vector entry, admission and handler effects, including state changes
that affect synchronous bank/cadence decisions or async packet triggers.
Cycle-exact latency and physical injector response belong to board validation. [Running-fuel command contract](../docs/analysis/FACTORY_FUEL_INTEGER_HANDOFF.md)

## Mandatory admission rule

**Each routine shall enter the new tree through semantic review, so the new tree represents genuine progress rather than duplication.** The [binding admission policy](contracts/semantic_admission.md) governs every module. Unreviewed drafts are not admitted or counted as migrated.

## Migration procedure

1. Inspect factory bytes, instruction starts, call graph and dependencies.
2. Read the existing C bodies, helper functions, ownership maps, supplemental
   pseudo-source and existing comparison evidence. Retain correct work.
3. Write organized high-level pseudo-source in this tree, with literal
   machine-state notation for flags, stack, bus order and opaque boundaries.
4. Record actual differences from legacy source; distinguish proven errors,
   omitted machine effects, host abstractions and uncertain interpretations.
5. Map exact instruction addresses, source evidence, review scope and
   remaining unknowns. Update the module index and migration inventory.
6. Record accepted semantic reviews in the independent fidelity ledger
   at docs/audit/source_fidelity_reviews.json using its content hashes and
   evidence requirements. Native compilation is a later phase.

Statuses: pending_review (not migrated, NOT missing); draft (work in progress outside admitted modules); scoped_verified (specific behavior verified, limits explicit); semantic_reviewed (complete declared resident scope reviewed with evidence).
A copied body, a green test or an address reference alone cannot justify
semantic_reviewed.

Existing reconstruction: 465 indexed routines, 253 resident entries,
14,523 rooted starts, 44 alternate starts. All 14,567 decoded addresses
have references or explicit supplements. Those metrics are not lost
when initializing migration tracking here.

First example: [F564 multiply](modules/math/F564_rounded_saturating_multiply.pseudo.c).
It retains previously established evidence, but is not certified beyond
that scope. The other legacy routines are queued for migration.

Do not edit legacy source during migration or build these pseudo-source
files into a BIN. Record raw addresses where meaning is uncertain.
Use [machine-state notation](contracts/machine_state.md) and
[correction records](audit/corrections.csv).

Run from repo root:
```sh
python "Semantically structured pseudo-source/tools/check_structure.py"
```
This checks the parallel tree and frozen legacy source, not semantic equivalence.

## Cumulative significant findings register

The root [Significant Findings.pdf](../Significant%20Findings.pdf) is the
living engineering reference for significant reconstruction discoveries.
Every semantic-review batch must evaluate new findings for inclusion.
Use stable SF identifiers; distinguish factory observations, engineering
interpretation, prior host abstractions, corrected errors and open scope.
Record exact addresses, evidence and the applicable audit/PR references.
Do not promote scoped review to full semantic equivalence. Update the
editable register and regenerate the PDF in the same PR whenever findings
or their evidence status change.

Editable source: docs/audit/significant_findings.txt. Regenerate from the
repository root with:

```sh
node tools/source_fidelity/render_findings.js docs/audit/significant_findings.txt "Significant Findings.pdf"
```

The text uses explicit section separators (`===`), numbered finding headings
(`# `) and evidence lines (`@ `). Add pages rather than overflowing existing
ones. Update issue-date/footer text in the renderer for later issues.

## Live verification and progress

CI runs `tools/check_anchors.py`, `tools/check_startup_joins.py`, and `tools/report_progress.py` within the semantic tree. These check bytes, ownership and connectivity, not statement semantics. Job summary reports distinct instruction and inventory coverage.

See [reviewed state joins](contracts/reviewed_state_joins.md), [external caller interfaces](contracts/reviewed_external_interfaces.md), and [maintenance batch 12](audit/MAINTENANCE_BATCH_12.md).
