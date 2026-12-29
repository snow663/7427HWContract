# Batch 22 — Slot 7 transmission output and connection probe

Baseline `f2cc3d2`. All three push workflows passed on that commit.

| Caller | Resident target | Scoped evidence |
|---|---|---|
| $7B1B | $C514 | 32 instruction starts through RTS at $C56E. The service selector bypasses the normal inhibit reads. The option test follows both shared-shadow updates and precedes the TCC state update and device write. |
| $7B1E | $F5DC | Five instruction starts through RTS at $F5E7. The signature comparison preserves X. JSR $180C pushes $F5E7 above slot 7's $7B21 continuation. The external implementation determines whether it returns and what state the caller observes. |

The existing C output and probe routines agree with the reviewed branches. Their configuration bounds, task callbacks and failure statuses model host interfaces. BMHM reads the raw indexed byte and uses a native call frame. No new address roles were assigned.

Rebuilt the frozen C slot 7 fixture and reran its contract suite and all 400,081 C/ROM comparisons. The suite exercised all 43 output/probe/wrapper starts, including the 37 newly admitted here. Its external and downstream fixtures bound what those joined cases establish. The new pseudo-source was separately checked against the byte anchors and admission ledger. It is not executed by the legacy C suite.

Slot 7 now has three of five resident targets scoped. The remaining targets are the background IAC at $9E99 and the shift lamp at $ACA7. The optional external $180C body is a separate dependency.
