# Mandatory semantic admission rule

**Each routine shall enter the new tree through semantic review, so the new
tree represents genuine progress rather than duplication.**

This is a mandatory acceptance rule, not a preference. No bulk copying,
unreviewed port, placeholder module or mechanical translation may be
admitted to modules/ or counted as migrated. Work-in-progress analysis
belongs in the audit worklist or an unmerged working branch, not in the
admitted module inventory.

Before admission, examine the original instruction bytes and actual
control/data flow, compare existing implementations and dependencies,
resolve or explicitly bound discrepancies, and document the reviewed
behavior. Preserve correct legacy work, including previously established
comparison evidence; rewriting correct code is not required.

Each admitted module must have a content-bound review record in
audit/admission_reviews.json: exact module blob identity, factory instruction
PCs, source evidence identities, reviewer, findings, reviewed scope,
remaining limitations and admission decision. Changes to the module or
its bound evidence invalidate the record until it is reviewed again.
The structure gate rejects missing, stale or orphaned admission records.

Admission statuses:
- scoped_verified: reviewed behavior is supported within a declared scope;
  remaining effects are explicit and cannot be counted as complete.
- semantic_reviewed: the declared full resident scope has independent
  source-fidelity ledger coverage, including instruction and applicable
  edge/entry/boundary review units. No open semantic scope is permitted.

Neither status can be awarded merely for creating a file, reproducing
assembly as text, passing structural checks or copying legacy comments.
A reviewed module may retain its original implementation if accurate.
Unresolved engineering meaning may retain a raw address; unresolved
resident behavior must remain visible. No native compilation prerequisite.

Preserve the frozen legacy pseudo-source tree. Changes to its baseline
require an explicit, separately reviewed decision. The original 465
routine and 253 entry inventories remain the migration worklists.
