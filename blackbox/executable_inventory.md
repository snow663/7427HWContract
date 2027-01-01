# OS 16263425 executable-code inventory

The exact 524,288-byte donor (SHA-256
`96944509df1f725a2b70af8ab8af9947c7fd7469efe9d9306679ac85ffd129cc`)
was re-scanned with the pinned CPU32-aware decoder, prior replay/static
instruction starts, profile vector/task/entry roots and reviewed dispatch
tables. Direct calls and branches, conditional fallthroughs, and known
indirect target candidates were followed without admitting arbitrary data
as instruction starts. This reproduces the wider Process Tree count checked
in `transfers.py`: 77,321 instruction starts and 281,236 nonoverlapping
bytes, with zero decoder/overlap conflicts. It is not a new dynamic replay.

| Whole-file classification | Bytes |
|---|---:|
| Rooted decoded executable | 281,236 |
| Known data structures and pointer tables | 9,578 |
| Repeated zero/FF/ILLEGAL-word fill regions | 172,782 |
| Low directory payloads (segments 2–7, provisionally excluded) | 51,484 |
| Unclassified | 9,208 |
| **Total** | **524,288** |

The four merged fill spans are 0024DC–003FF9 (zero),
004000–007FFF (FF), 01491C–01FFFF (repeated CPU32 ILLEGAL word 4AFC),
and 066F14–07FFFF (zeros and terminal 4AFC). They are exact pattern
observations, not declarations of safe free space. No atlas code lies in
the six contiguous low directory payloads 008000–01491B; their exclusion
is provisional for this workload. The 9,578 structure bytes are the union
of existing atlas structures, profile data, and reviewed dispatch table cells.

**53.6415%** of the entire image is decoded executable code. For an
explicit conditional upper bound on possible code space, count every
remaining unclassified byte as potentially executable:
281,236 + 9,208 = 290,444 bytes. **96.8297%** of that denominator
is rooted decoded code. This is not a proof of reachability, exhaustive code
classification, code completeness beyond the mapped image, or semantic
equivalence. Of the old 138 outside-atlas entry starts, 133 are now exact
decoded starts; five are outside the mapped file. Six fixed external call
sites exist in the wider transfer review; one is additional to the old atlas.

| Evidence tier | Instructions | Bytes |
|---|---:|---:|
| Observed in the original 512-round quiet replay | 18,290 | 67,386 |
| Not observed in that quiet replay (static map; other tests may execute them) | 59,031 | 213,850 |
| Total rooted decoded | 77,321 | 281,236 |

The later subsystem replays have not yet been consolidated into a single
instruction-PC bitmap; 23.9607% is the **quiet-replay lower bound** by
decoded bytes, not the cumulative execution coverage. Historical semantic
claims are independently maintained; decoded code is not semantic coverage.

There are 37 remaining unclassified intervals. Three largest are
021FC6–022B7B (2,998 B), 020874–0211C5 (2,386 B), and 020044–02054D
(1,290 B). Together they comprise 6,674 bytes. Several contain data-like
records/pointers; smaller gaps include candidate boot routine code.
Do not treat their contents as classified merely on appearance.

Reproduce with Capstone 5.0.7 and the exact donor:

```sh
python blackbox/executable_inventory.py "$BLACKBOX_BIN"
```

[Machine-readable summary](executable_inventory.json) and
[complete byte partition](executable_spans.csv). The original annotated
atlas is preserved; no prior evidence files or raw ROM are modified.
