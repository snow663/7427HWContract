# Repository consolidation — 2026-12-06

Audit base: `39aa01389f4db227abfea5ed918e1aacaa0233f1` (merged PR #67). Initially 21 remote branches.
GitHub auto-delete-on-merge is disabled. Main is the default branch;
`work/pseudo-source-development` is the active canonical reconstruction.
Main is 4 commits ahead and 92 behind the audit base, with the PR #53 stack
local correction as its unique content. Keep both permanent branches until
a separately reviewed release/default-branch synchronization is appropriate.

## Branch dispositions

| Branch | Disposition |
|---|---|
| main | Retain; preserves PR #53 history |
| work/pseudo-source-development | Retain; canonical work |
| pr/audit-artifact-bus-integration | Prune; tip is an ancestor of canonical |
| pr/audit-cpu-arithmetic-integration | Prune; tip is an ancestor of canonical |
| pr/complete-output-timer-handlers | Prune; tip is an ancestor of canonical |
| pr/disassembly-source-fidelity-gates | Prune; tip is an ancestor of canonical |
| pr/integrate-resident-input | Prune; tip is an ancestor of canonical |
| pr/integrate-resident-pressure | Prune; tip is an ancestor of canonical |
| pr/resident-diagnostic-closure | Prune; tip is an ancestor of canonical |
| pr/resident-information-closure | Prune; tip is an ancestor of canonical |
| pr/resident-input-closure | Prune; tip is an ancestor of canonical |
| pr/resident-pressure-closure | Prune; tip is an ancestor of canonical |
| pr/semantic-startup-acquisition | Prune; tip is an ancestor of canonical |
| pr/semantic-startup-first-pass | Prune; tip is an ancestor of canonical |
| pr/semantic-startup-retained | Prune; tip is an ancestor of canonical |
| pr/significant-findings-register | Prune; tip is an ancestor of canonical |
| fix/7c63-stack-local | Prune; ancestor of main |
| pr/whole-controller-replay | Prune only with empirical archive; ancestor of empirical branch |
| audit/independent-equivalence-2026-11-24 | Preserve exact tip as tag archive/independent-equivalence-2026-11-24 before pruning |
| pr/resident-startup-join | Preserve exact tip as tag archive/resident-startup-join-pr58 before pruning |
| pr/empirical-controller-replay | Preserve exact tip as tag archive/empirical-controller-replay-pr62 before pruning |

Historical PR #58 (startup join), #60 (persistent replay), and #62
(empirical replay) are not current semantic-source candidates. Their old
experiments are preserved in the archival commit histories, not merged over
the frozen legacy tree. Do not treat failed/unfinished replay as accepted
semantic evidence. Close stale PRs only once archive tags are confirmed
(branch deletion may close them automatically). Resume useful work from the
canonical branch later with fresh review. No unique historical tip may be
discarded without a durable ref.

## PR #53 reconciliation

ROM instruction $7C63 (A3 00, SUBD 0,X) uses the saved word at entry_SP-1:
PSHB $7C34, PSHA $7C35, TSX $7C62, PULX $7C76. The newer global indexed map
already identifies stack_relative; the old scheduler and listing maps did
not. Restore this classification in both generators and generated maps,
including the full listing inventory, hardware-only view, test matrix and
scheduler callee summary. This removes one false hardware-facing candidate.
The full listing row is preserved as STACK_RELATIVE, not deleted.
The matrix includes the next actual eighth PC after removal, $B9D9.
No factory instructions or legacy pseudo-source bodies changed.

## Safe cleanup procedure

After this PR passes CI and merges, run from a Git clone with write access:
```sh
git checkout work/pseudo-source-development
git pull --ff-only
python tools/maintenance/consolidate_branches.py
python tools/maintenance/consolidate_branches.py --apply
```
The script checks every audited tip and actual ancestry; creates three exact
archive tags and prunes remote branches in one atomic push with per-ref
leases. It refuses unknown or changed branches and unmerged maintenance
work. It is a manual tool, not an auto-running workflow; requires user Git
credentials. If GitHub refuses atomic push or branch deletion, no fallback
destructive action is attempted. Local branch refs are untouched.
Review [branches](https://github.com/snow663/7427HWContract/branches) after running.

## Branch policy going forward

Maintain one active development branch and at most one short-lived review
branch for the current batch. Keep main as the stable/default branch until
synchronized deliberately. Once exact-head CI passes, merge, verify ancestry,
and remove the review branch. Do not create a new batch while an unrelated
maintenance or source PR remains unresolved. Archive uniquely valuable
abandoned experiments by immutable commit/tag before pruning; never merge
obsolete experiments merely to remove a branch. Enable GitHub Settings >
General > Pull Requests > Automatically delete head branches (repository
owner/admin action). Keep findings PDF current in the same semantic PR.

This is a maintenance record, not a semantic admission. Existing legacy
pseudo-source tree hash remains 384f06f701f31720f50558b37a638b8a321659c3.

## Superseding single-main policy (2026-12-07)

Owner directive: after PR #69, use `main` for ordinary factory reconstruction,
corrections, tests, documentation and semantic admission. Branch only for new
features or actual deviations; delete merged heads. Preserve both pre-merge
histories. The earlier branch policy and cleanup script above are historical,
not instructions to recreate the retired development branch or rerun cleanup.
The owner archived the four exact historical tips as `Archive/Audit`,
`Archive/resident`, `Archive/replay`, and `Archive/empirical`; all four refs
were verified before branch deletion. PRs #58, #60 and #62 are closed unmerged.
Automatic head deletion and auto-merge are enabled. No claim of semantic
completion is made by this consolidation. Continue exact evidence checks and
findings PDF maintenance for each batch on main.
