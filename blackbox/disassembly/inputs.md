# Four inputs, one code and a pending report

[Disassembly](README.md) · [Symbol index](index.md) · [Startup trace](input_trace.csv) · [All input patterns](input_cases.csv)

OS 16263425 reads four active-low bits at `$C000.w`. It accepts a change separately for each bit after two matching samples. A second task packs the accepted levels into a four-bit selector and decodes it to one of eight codes. The report logic translates a changed code again. For example, four low levels give **selector 15, code 5 and report byte 8**.

The short-form address `$C000.w` is sign extended to `$FFFFC000`. The emulator aliases it to `$00FFC000`. The same convention applies to the short RAM operands. The software evidence does not identify connector pins, the physical switch, or a vehicle state for each code.

## The path through the two tasks

1. The [one-tick job](listing/050000.lst#L3495) calls [sample_c000_inputs](listing/05C000.lst#L3519) at `$053A4C`. Four separate BTST instructions test bits 2, 3, 4 and 1. A clear bit produces 1. The byte can be sampled at four different instants.
2. The [filter](listing/05C000.lst#L3542) compares each value with its own previous sample. A difference updates only the candidate. Equality copies the value into the accepted byte. One bouncing input cannot hold up the other three.
3. In the [two-tick job](listing/048000.lst#L7), `$0482EC` calls [run_change_reports](listing/064000.lst#L2208) before `$048492` calls [pack_input_code](listing/05C000.lst#L261). The decoder runs when the byte at `$0148ED` is zero, as in this image. A code computed on this pass is available to the reporter on a later pass.

| Bit of C000 | Previous sample | Accepted byte | Packed bit |
|---:|---|---|---:|
| 2 | `$ADCC` | `$ADC8` | 3 |
| 3 | `$ADCD` | `$ADC9` | 2 |
| 4 | `$ADCE` | `$ADCA` | 1 |
| 1 | `$ADCF` | `$ADCB` | 0 |

The [first jump](listing/05C000.lst#L299) uses D3.W. A lower-bound check sends selectors 0, 1 and 2 directly to [code zero](listing/05C000.lst#L324). The encoded base is `$023768`, so index 3 lands on the first pointer at `$023774`. The [second jump](listing/04C000.lst#L3343) uses the code at `$ADC6` as an index into eight pointers at `$023922`. The case order differs from the address order of the case bodies.

| C000 masked with `$1E` | Packed selector | Code at ADC6 | Report byte at FFB37E |
|---|---:|---:|---:|
| `$18` | 9 | 1 | 1 |
| `$12` | 12 | 2 | 2 |
| `$14` | 5 | 3 | 3 |
| `$06` | 6 | 4 | 9 |
| `$00` | 15 | 5 | 8 |
| `$0A` | 10 | 6 | 7 |
| `$0C` | 3 | 7 | 6 |
| Other nine patterns | 0, 1, 2, 4, 7, 8, 11, 13, 14 | 0 | 0 |

## When the report changes

[check_input_report_time](listing/04C000.lst#L3326) subtracts the last report tick at `$A4BE` from the current tick at `$9D6E` with 16-bit wraparound. The unsigned difference must reach the word at `$00EFE8`, which is 16 in this donor. The [change check](listing/04C000.lst#L3334) then compares the current code with the last reported code at `$A4C0`. An unchanged code leaves the timestamp alone. The interval is measured from the last report, so a late change can be reported on the next check.

[store_input_report](listing/04C000.lst#L3370) stores the translated byte at `$FFB37E`, calls [mark_item_pending](listing/060000.lst#L1437) with item 4 and saves the current tick and untranslated code. Item 4 corresponds to bit 4 of `$B3AD`. Setting an already pending bit leaves the pending count at `$B3B0` unchanged. A new bit increments the count up to 255. Staging a report does not establish that a frame was transmitted.

## What ran

The [quiet replay](input_trace.csv) records the first result and each change for each stage. With the modeled C000 inputs held low, these observations occurred in this order.

| Round | Software tick | Observation |
|---:|---:|---|
| 0 | 1 | Sampling sets the four candidates to 1. Accepted values remain zero. |
| 1 | 2 | The reporter has no new value. The decoder reads the old accepted bytes and returns 0. The sampler then accepts all four changes. |
| 3 | 4 | The decoder sees selector 15 and stores code 5. |
| 15 | 16 | The first eligible change stores byte 8 and remembers code 5. |

There were 513 samples, 256 decodes and 256 visits to the report check. The model reached the four-input report store once. The model supplies no wall-clock duration or physical input measurement.

## Independent routine tests

[input_path.py](../input_path.py) uses a separate emulator instance. For each of 16 steady old patterns and 16 new patterns it checks both sampling steps, flips the unrelated bits on the second read, and runs the decoder. A separate mixed transition checks that only stable channels advance. The report block runs from `$04EA94` to `$04EAFA` with a prepared local frame. The tests check ticks 15 and 16, an unchanged code, wraparound, duplicate suppression and counter saturation. All 256 old-to-new pairs passed. These synthetic visits are excluded from the R marks and the visit counts in [cases.csv](cases.csv).
