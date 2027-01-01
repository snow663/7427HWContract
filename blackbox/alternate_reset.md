# Active-run signature, alternate restart and pending report

OS 16263425; exact private donor SHA-256
`96944509df1f725a2b70af8ab8af9947c7fd7469efe9d9306679ac85ffd129cc`.

The [shutdown study](shutdown_retention.md) proved the completed shutdown
signature and retention checksum. This follow-up separates the active-run
marker from the retained-memory validation flag and links it to the scheduler's
pending-report machinery.

## Startup decision

- `0425A6–0425B4`: compare retained longword FFBE80 with BD38391D;
  SEQ/NEG converts equality to 1 and writes FFAF84.
- `0425B8–0425CE`: only 78AC5B06 invokes the retained-region sum
  checker 062544. Any other signature publishes fresh flag FF9D53=1
  without consulting that sum.
- `0425F2–04260A`: fresh=1 invokes the destructive retained-block test
  059CCA (A5, 5A, zero). Fresh=0 skips it.
- `042610`: write BD38391D to FFBE80 in all successful startup cases.
  The old signature's equality remains in FFAF84, so it cannot be inferred
  from the newly written FFBE80.
- The earlier volatile RAM test clears FF9C38 independently of retention.

The fixture took an actual qualified running snapshot (round 36, active
signature, gain latch 1, retained sum 50FE). It copied application RAM
FF9800–FFBFFF into fresh CPU/peripheral models, either beginning at 020800
or executing the decoded reset vector 000800. The latter checks the boot
software path, not physical reset or hardware keep-alive. Synthetic controls
modify only the starting signature/checksum word.

| Restart input | Entry | FFAF84 | FF9D53 | Sum checked? | Retained pattern writes at FFBEA4 |
|---|---|---:|---:|---|---:|
| Live active signature, sum 50FE | 020800 | 1 | 1 | No | 3 |
| Active signature, sum 0000 | 020800 | 1 | 1 | No | 3 |
| Unknown signature, sum 0000 | 020800 | 0 | 1 | No | 3 |
| Shutdown signature, sum 0000 | 020800 | 0 | 0 | Yes | 0 |
| Shutdown signature, sum 0001 | 020800 | 0 | 1 | Yes | 3 |
| Live active signature, sum 50FE | 000800 | 1 | 1 | No | 3 |

All six reach scheduler idle and rewrite the active signature; all clear
the volatile gain latch. The sum at checker **entry** is the input sum;
later changes to the retained region (including during validation/startup)
must not be mistaken for the value checked.

## Report admission

```
FFBE80 previous signature
  -> 0425A6..0425B4 -> FFAF84 (active-run restart observed)
  -> 031AD2..031AE6 -> FFACE4
                       AND FFACE7 (sticky qualification)
  -> 04EB10..04EB1E -> mark_item_pending(3)
                       paced by elapsed FF9D6E - FFA4B8 >= ROM[00EFE4]
  -> FFB3AD bit 3; increment FFB3B0 only if newly pending
```

066972 seeds FFACE7=1. The first invocation of 031978 copies FF9811 to
FF9824 (03198C); when FFACE7 is still nonzero, 031AB4–031ACE replaces
it with NOT(bit2 OR bit0) from FF9824. Once zero, that update skips itself.
The active-run latch and qualifier together determine FFACE4. The separate
04E420 copy of FFAF84 to a stack byte is immediately overwritten by 04E426
and 04E42C; do not assign a second behavioral dependency from the mere read.

The stock pacing word 00EFE4 is 32. In all three unblocked active restart
cases, the original scheduler sets FFACE4 at tick 8 and calls 061BDE with
item 3 at ticks 32 and 64. Tick 32 sets the pending map bit, increments the
count and advances FFA4B8. Tick 64 finds the bit already set; the timestamp
still advances. In the non-active cases the qualifier remains set but the
gate and pending bit remain clear. The two additional deliberate input
controls set FF9811 bit 0 or bit 2 at restart idle before the first
031978 execution; each checks the sticky qualification independently.
These controls do not prove what physical inputs generate those bits.

Item 3 is a **pending report index**, not a DTC number. This study does not
prove transmission, report payload, or the physical cause of a reset.
Startup hardware-fault branches (early volatile/retained RAM test failure,
065DC4) and the origin and meaning of FF9811 bits 0/2 remain open.

## Reproduce

```sh
python blackbox/trace_alternate_reset.py "$BLACKBOX_BIN" --emit /tmp/alternate_reset.csv
python -m unittest discover -s blackbox -p test_alternate_reset.py -v
```

[Chronological observations](alternate_reset.csv) record pre-instruction
state; the row at a write instruction is before that write. The replay
checks the exact image identity, qualified live source, destructive-test
count, restart branch, report admission, pacing and unchanged ROM.
