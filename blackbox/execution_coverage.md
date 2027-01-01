# Consolidated instruction-entry coverage — OS 16263425

Exact original donor SHA-256
`96944509df1f725a2b70af8ab8af9947c7fd7469efe9d9306679ac85ffd129cc`.
This batch re-runs 26 existing offline experiments and records PC-entry
membership against the [wider executable inventory](executable_inventory.md).
It does not rewrite the static map, calibration or original replay tests.

## Result

| Evidence tier | Unique starts | Unique instruction bytes | Mapped bytes |
|---|---:|---:|---:|
| Original quiet boot | 18,290 | 67,386 | 23.9607% |
| ColdBoot-derived fixtures | 28,889 | 105,254 | 37.4255% |
| Isolated fixtures (including overlapping starts) | 13,099 | 45,916 | 16.3265% |
| Isolated only, not in boot fixtures | 4,197 | 14,728 | 5.2369% |
| **Union of all 26 suites** | **33,086** | **119,982** | **42.6624%** |
| Not reached in these suites | 44,235 | 161,254 | 57.3376% |
| Total rooted executable inventory | 77,321 | 281,236 | 100% |

The increase over the original quiet run is 14,796 unique starts and 52,596
code bytes. All observed starts are in the wider rooted inventory; zero
unmatched or odd PC observations. The 1,066 fixture creations comprise 78
ColdBoot-derived and 988 isolated fixtures. A creation is not necessarily
one test case (some fixtures are reused across many cases). Boot-capable
fixtures also make some direct calls, so the boot-fixture total is not
claimed as exclusively natural scheduler reachability.

| Region | Reached starts | Reached bytes / decoded bytes |
|---|---:|---:|
| Bootloader | 133 | 458 / 6,966 |
| Application entry/metadata area | 19 | 112 / 118 |
| Lower application | 12,371 | 43,986 / 115,736 |
| Upper application | 20,563 | 75,426 / 158,416 |

The denominator here is the 281,236 decoded executable bytes, not the
524,288-byte entire image or the 290,444-byte conditional executable upper
bound. Instruction-entry hooks include addresses at modeled execution
boundaries (e.g. scheduler idle and CPU32 table emulation); they are not a
physical instruction-retirement counter. The four explicit security replay
host-stub PCs are excluded from that suite. No new control-flow closure,
semantic byte coverage or physical validation is implied by reaching a PC.

## Persistent PC map

- [execution_coverage.json](execution_coverage.json) contains per-suite
  counts, source hashes, bitmaps' hashes, region totals and ranked entry
  candidates.
- `execution_pc_map.csv.gz` contains every one of the 77,321 instruction
  starts, width and two 26-bit suite-membership masks. Bit index is the
  zero-based index in `suite_order`, with low bits first; the masks denote
  boot-capable or isolated fixture groups. All-zero masks mean no recorded
  entry in these suites, not unreachable code. PC offsets are hexadecimal.
- [execution_unreached.csv](execution_unreached.csv) contains 2,254 contiguous
  unreached code intervals. These intervals are not a count of missing routines.
- The original 37 unclassified intervals are separate from these decoded but
  unreached ranges.

Prioritize the 143 unreached starts in the original entry index. Highest
old-atlas direct inbound call-site counts: 063A58 (10), 0659E4 (10), 06016E
(8), 063EB6 (5), 062E60 (4). These are ranking hints; not a proof of reachable
paths or of the number of all calls in the wider static map.

Near the existing observed paths, 063EB6 is gated by the sentinel check
at 048888 and the C012 flag, or by the 048982 comparison to retained BE72.
The separate 06016E caller at 0490BA is gated by ROM A3AC indexed and
RAM 9E06 indexed at 049096 and 0490A2. Trace producer/consumer contracts
and exercise the missing branches under legitimate bounded fixture inputs.
The still-unobserved startup memory-failure handler 065DC4 remains a
high-value exception path. Do not force arbitrary internal states and call
that an integrated normal-operating scenario.

## Reproduce

Requires the exact private donor, pinned Unicorn 2.1.4 and Capstone 5.0.7.
Use new worker and result directories; no raw ROM is emitted. Each worker
checks the original replay assertions and retained reports where supplied,
collects two membership bitmaps and atomically saves its result only after
successful checks. Combining uses the original CPU32-aware decoder to
recover each width inside the static inventory's code spans. The snapshot
tests reconstruct every suite bitmap and check its hash.

```sh
python blackbox/execution_coverage.py "$BLACKBOX_BIN" --work /tmp/new-coverage-workers --out /tmp/new-coverage-results --jobs 4
python -m unittest discover -s blackbox -p test_execution_coverage.py -v
```

Use `--combine-only` only on worker maps from the same checked collection.
The generated summary, gzip PC map and uncovered CSV are sufficient to
recover all per-suite memberships without repeating the experiments.
