# Demand-change fuel gain latch: stop/restart lifecycle

Exact OS 16263425 donor, SHA in [reference.json](reference.json). Follow-up to
[transient fuel §1.2](transient_fuel.md). The program and calibration are
unchanged. This is an offline CPU32/peripheral-model test, not a vehicle test.

## Static and dynamic links

An aligned literal-word scan of the full 512 KiB file finds only two occurrences
of 9C38: operands at 05AC76 and 06477E. The decoded instructions are
05AC74 `move.b d3,$9c38.w` (D3 set to 1 at 05AC72), and 06477C
`tst.b $9c38.w`. The branch at 064780 bypasses the decay if zero.
This scan is not proof against indexed, aliased or wider writes.

The hooked original-instruction replay finds the following *additional* links:
- Bulk startup RAM test/clear 06429E writes A5A5A5A5, 5A5A5A5A and then
  00000000 at FF9C38, covering both the latch and gain words; 0633B6 reads
  the test value after each write.
- Initialization call 066646 -> 065E0C seeds FF9C3A from B486; store at
  065E1C. In this boot, ECT internal code 94 gives 0DE7.
- Qualified normal reference command 02F0F4 calls 05AC6C; at 05AC74 the
  latch is unconditionally set before demand-change qualification. The
  first actual write is reference event 6, round 23.
- The 160-tick job 05C962 calls 065F2A at 05C9EE, and that wrapper calls
  06477C at 065F30. When FF9C38 is nonzero, 064798 reads FF9C3A and 0647A4
  stores the gain multiplied by B4CA at the current ECT index, divided by 2048.
- 05ACE6 reads FF9C3A for the positive-demand-change computation. The
  gain is distinct from the per-channel extra-term decay table B4A8.

## Retained run

Boot, 18 initial timer rounds, 18 modeled references and intervening timer
rounds, 200 timer rounds without references (run latch falls), then 18
references and timer rounds (run latch requalifies). No internal latch or gain
is forced. The reference/voltage/sensor inputs use the existing ReferenceBoot
fixture. The interrupt budget is increased to 750,000 instructions as in the
atlas replay to allow the stock segment checks.

| Phase | Observed latch | Gain |
| --- | --- | --- |
| Startup RAM clear | 0 | initially 0 |
| Stock seed | 0 | 0DE7 |
| First normal reference | 1 | 0DE7 |
| No-reference timeout, round 159 | 1 | 0DE7 -> 0D83 (ECT internal 77) |
| Normal references resume | 1 | 0D83 retained |

[56 overlapping memory accesses](delta_latch_lifecycle.csv) include the
bulk clear and later direct reads/writes. The original-instruction gain seed
and decay results are checked against independent integer table arithmetic.
The RAM hook covers any overlapping CPU access in either mapped alias.
The fixture preloads memory and supplies modeled peripherals; no physical
ECU behavior, key-off sequence or NV retention is established.

**Remaining:** Trace the full key-off/retained restart and any alternate bulk
initializers. A no-reference stop is not equivalent to ignition key-off.
The latch was not cleared in this bounded run, but no universal clear-site
exhaustiveness claim follows.

Reproduce using pinned dependencies from the Blackbox README:

```sh
python3 blackbox/trace_delta_latch.py "$BLACKBOX_BIN" --emit /path/to/new.csv
```
Compare with the checked-in CSV; the image is read-only.
