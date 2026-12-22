# BMHM $31 semantic dependency graph

[Browse all 388 modules](INDEX.md) · [Find a C symbol](indexes/legacy.json) · [Check the coverage](indexes/summary.json) · [See a transmission review](#transmission-review)

Use the semantic C to identify the behavior you want to keep. Follow its node back to the factory instruction addresses, inspect everything that crosses the boundary, then decide how the retained assembly will provide each effect. A node can have several entry points, share code with other paths or simply fall through into the next module.

## Look up a node

Run from the repository root in a full checkout. The normal commands use Python 3 and the repository's own audit tools. The optional `--schemas` check also uses `jsonschema`.

```sh
python3 semantic-graph/graph.py show pcm_fuel_base
python3 semantic-graph/graph.py show 802F
python3 semantic-graph/graph.py byte 0239
python3 semantic-graph/graph.py impact 7FD8 --summary
```

The first two lookups lead to [base pulse $7FD8](nodes/fuel/7FD8.json). The older C splits this work between `pcm_fuel_air_charge`, `pcm_fuel_base` and `pcm_fuel_base_publish`. The factory path comes in from `$7FD5`, executes 49 instruction starts covering 90 bytes, and falls through from `$802F` to `$8032`. Keep those two transitions in the assembly plan. The C function boundaries alone would suggest extra calls and returns.

The two calls to [multiply helper $F550](nodes/math/F550.json) illustrate why the caller matters. At `$7FE4`, X points into the stack. At `$7FF1`, X points at `$0238`. The store at `$7FE8` writes both `$0238` and `$0239`. The `byte 0239` query shows the low-byte read at `$F551` under `via_call` for the second call. The first pointer stays symbolic.

## Read a definition

IDs and CPU addresses use uppercase hexadecimal without a prefix. Select the ID in the [catalog](INDEX.md) to open the JSON, or select its name to read the reviewed C. `show` joins the node with its control transfers and order evidence.

| Question | Where to look |
|---|---|
| Which instructions does this own? | `starts` lists exact PCs, including discontiguous paths. [Owners](indexes/owners.json) maps each start back to one module. `entry_points` lists ways in. `resident_entries` identifies the separate resident inventory. |
| How is it reached and where can it go? | `incoming` and `outgoing` resolve in [edges](indexes/edges.json). Check fallthroughs, branches, calls, continuations, jumps, vector targets, slots, scheduler guards, arguments and external hooks. |
| What data crosses the boundary? | `inputs` and `outputs` are instruction PCs in `accesses`. Look up bytes in [RAM](indexes/ram.json), [hardware and external windows](indexes/hardware.json), [calibration](indexes/calibration.json) or [resident ROM](indexes/rom.json). `byte` includes [checksum strides](indexes/checksum.json) and known caller bindings. |
| Under what conditions? | `branches` describes each predicate. `requires` gives locally necessary branch outcomes. An empty list leaves upstream conditions open. `order_witnesses` links to [ordered transitions](indexes/order.json). |
| What must assembly preserve? | `machine` gives local register and CCR effects, live inputs by entry, stack operations, mask changes and exits. D is represented as A and B. Join each callee separately. `procedure_contracts` includes stack, interrupt-mask and nominal cycle bounds only at their documented roots, with their original assumptions. |
| What still needs evidence? | `source`, `source_blob`, `scope`, `open_scope`, `status` and `stream` link the definition to a specific review. Inspect unresolved pointers, optional hooks, dynamic calls and alternative instruction streams before drawing conclusions. |

A word access covers both logical bytes. A read-modify-write appears on both sides. Masks describe data dependency per byte, while the actual bus access still has its original width. A preserved bit or a self-copy cannot replace the writer that calculated its value. A conditional RAM clear is only evidence for the clear. For example, [EGR output](nodes/emissions/CDF7.json) reads `$01AF` at `$CE07` when `$0051` bit 4 is clear and `$004F` bit 7 is set. Review the duty writer at `$D2AE`, clear at `$F318` and refresh at `$74A2` separately. The command at `$CE0C` writes both `$3FD8` and `$3FD9`.

## Transmission review

```sh
python3 semantic-graph/graph.py impact --profile semantic-graph/profiles/transmission-review.json --summary
python3 semantic-graph/graph.py impact group.transmission > transmission-review.json
```

This hypothetical selection covers all 73 transmission nodes. It produces **4,321 items to review**. Each producer/consumer pair can contribute several byte-level checks. The count measures review work. It includes 20 incoming and 84 outgoing transfers, 443 writes, 35 device or external accesses, five ordered transitions and 29 retained modules that lose reachable code.

| Evidence | Decision to make before a rewrite |
|---|---|
| `$7A14` calls [input dispatch $AE85](nodes/transmission/AE85.json). After eight transmission calls, `$AE9D` calls [serial expiry $F781](nodes/serial/F781.json), then `$AEA0` calls [service status $F64E](nodes/service/F64E.json). | Keep or reassign the serial and service calls with their existing scheduler guard, cadence and order. Check the downstream services before changing the dispatcher. |
| [`$D9CA`](nodes/transmission/D9B7.json) clears mask `$12` at `$00A4`. The spark tests at [`$A808`](nodes/spark/A7D7.json) and [`$AAE8`](nodes/spark/AADC.json) overlap that write by `$02` and `$12` respectively. | Decide each surviving test bit separately. Inspect the remaining writers and their timing before choosing any replacement value. |
| [`$DBDF`](nodes/transmission/DAE2.json) writes `$015A`. Spark still reads it at `$A816` and `$AADC`. | Trace the meaning and lifetime of the value through both consumers. A surviving initializer alone cannot establish the running value. |
| 28 retained modules lose every vector-reachable start. [Shared math $F436](nodes/math/F436.json) loses 12 of 51 starts. | Review the lost paths individually. Keep the remaining live entries and their shared tails. |

Start by accounting for the two service calls in `$AE85`. That is a smaller, testable change than treating every instruction under a transmission label as disposable.

## Record a decision

Use exact module IDs, `group.<subsystem>` selectors, or a profile like [base pulse](profiles/base-pulse-review.json). `impact` rejects interior PCs and C aliases to prevent silent expansion to a shared owner. Use `show` first. Exit code 2 means outstanding review work, 1 indicates an invalid request or failed check, and 0 means the requested analysis completed without outstanding items.

The full report includes a `fingerprint` and keyed `obligations`. For `--review <file>`, copy that fingerprint into a JSON object with a `decisions` array. Each record needs the exact obligation `id`, a `decision` (`retain`, `remove`, `reassign`, `constant`, `simplify` or `cleanup`), a `reason` and an `evidence` reference. Duplicate, unknown and stale records are rejected. The tool checks the record format and scope. A reviewer must verify the supporting evidence.

The graph compares possible static paths before and after a cut. Calls retain their modeled continuations. A candidate writer may run in a different phase, and two paths may be mutually exclusive. Check retained opaque sites, runtime pointers, interrupts, hardware side effects and extension contracts independently. Even a fully annotated report keeps `build_authorized` false. This tool never edits assembly, emits a BIN or establishes cycle-optimality. Measure byte counts, branch reach, stack use and path cycles on a concrete assembly candidate, then compare its retained behavior with the stock trace.

## Reproduce the index

```sh
python3 semantic-graph/graph.py check
python3 semantic-graph/graph.py check --schemas
python3 tests/test_factory_semantic_graph.py
python3 semantic-graph/graph.py export build/bmhm-graph
```

`check` reconstructs and compares the 400 generated files. `build` regenerates the catalog, nodes and indexes from the reviewed evidence. `export` requires a new or empty directory and includes full `instructions.jsonl`, `flow.jsonl`, `sites.jsonl` and `resources.jsonl` tables alongside the machine-readable snapshot. The [schemas](schemas/) describe the records.

The [semantic inventory](../Semantically%20structured%20pseudo-source/module_index.csv) has 388 reviewed modules across 15 subsystems. The [legacy inventory](../pseudo-source/routine_index.csv) has 465 routines. Of these, 456 have a primary mapping and nine remain [host contracts pending review](host_interfaces.json). Forty-two semantic modules have no primary legacy symbol. The generator checks coverage in both directions and preserves the original review scope.

The [stock assembly](../source/stock_assembly/bmhm-stock.s) and recorded ROM supply 14,523 vector-reachable instruction starts plus 44 alternate starts. The [summary](indexes/summary.json) records the ROM digest, 6,678 data-access sites, nine external execution sites and the differences between resident and procedure roots. For instance, `$ABCB` has a resident entry but no stack contract at that address. No adjacent contract is inherited.
