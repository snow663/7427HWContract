# Indexed jumps in OS 16263425

[All selector values and targets](cases.csv) · [Unique jump edges](jumps.csv) · [Input path](inputs.md) · [Symbol index](index.md)

Each link opens the jump instruction. The preceding MOVEA.L reads a big-endian longword at the encoded base plus four times the selected word. The range is decimal and inclusive. The replay column lists the exact indices used in 512 timer rounds and startup. A dash means the jump did not run.

| Jump | Source | Base | Range | Bounds | Targets | Replay |
|---|---|---|---|---|---:|---|
| [select_d2_case](listing/028000.lst#L1485) | D2.B | `$023706` | 0–6 | upper guard at `$029182` | 7 | – |
| [select_a4f7_case](listing/028000.lst#L1874) | $A4F7 | `$02371E` | 1–7 | lower guard + layout at `$029666` | 5 | 7 |
| [dispatch_descriptor](listing/028000.lst#L3298) | Descriptor byte +4 | `$023346` | 0–20 | layout | 21 | 5, 7, 9 |
| [dispatch_98e0](listing/02C000.lst#L3058) | $98E0 | `$023ABC` | 0–4 | layout | 5 | – |
| [dispatch_bea7](listing/030000.lst#L1033) | $BEA7 | `$0234E6` | 0–15 | layout | 12 | 0 |
| [dispatch_a408_first](listing/030000.lst#L2942) | $A408 | `$0236CE` | 0–6 | layout | 7 | 0 |
| [dispatch_a408_second](listing/030000.lst#L3012) | $A408 reloaded | `$0236EA` | 0–6 | layout | 7 | 0 |
| [dispatch_ae2a_update](listing/034000.lst#L43) | $AE2A before update | `$022F80` | 0–15 | upper guard at `$034520` | 14 | 0, 2, 3 |
| [dispatch_ae2a_result](listing/034000.lst#L447) | $AE2A after update | `$022FC0` | 0–17 | layout | 5 | 0, 2, 3 |
| [dispatch_a4fd](listing/038000.lst#L1473) | $A4FD | `$023B34` | 0–4 | layout | 5 | 0 |
| [dispatch_aeb0](listing/040000.lst#L1520) | $AEB0 | `$023B20` | 0–4 | upper guard at `$042010` | 5 | – |
| [select_aa58_case](listing/048000.lst#L372) | D0.B argument | `$023982` | 0–7 | layout | 6 | 0, 1 |
| [dispatch_local_490f6](listing/048000.lst#L989) | Local byte at A6-2 | `$023B0C` | 0–4 | upper guard at `$0490E6` | 5 | – |
| [select_test_a_first](listing/048000.lst#L1364) | $A380[D1] first test | `$023008` | 0–4 | layout | 5 | – |
| [select_test_b_first](listing/048000.lst#L1391) | D0.B second test | `$02301C` | 0–4 | layout | 5 | – |
| [select_test_c_first](listing/048000.lst#L1417) | D0.B third test | `$023030` | 0–4 | layout | 5 | – |
| [select_result_d_first](listing/048000.lst#L1456) | D2.B first result | `$023044` | 0–4 | layout | 5 | – |
| [select_result_d_alt](listing/048000.lst#L1485) | D2.B alternate result | `$023058` | 0–4 | layout | 5 | – |
| [select_result_d_again](listing/048000.lst#L1510) | D2.B final result | `$02306C` | 0–4 | layout | 5 | – |
| [select_10_at_4c4da](listing/04C000.lst#L248) | A380 group $10 | `$023566` | 0–4 | layout | 5 | – |
| [select_10_at_4c502](listing/04C000.lst#L271) | A380 group $10 | `$02357A` | 0–4 | layout | 5 | – |
| [select_10_at_4c556](listing/04C000.lst#L304) | A380 group $10 | `$02358E` | 0–4 | layout | 5 | – |
| [select_11_at_4cad4](listing/04C000.lst#L761) | A380 group $11 | `$02361A` | 0–4 | layout | 5 | – |
| [select_11_at_4cafc](listing/04C000.lst#L784) | A380 group $11 | `$02362E` | 0–4 | layout | 5 | – |
| [select_11_at_4cb50](listing/04C000.lst#L817) | A380 group $11 | `$023642` | 0–4 | layout | 5 | – |
| [scan_bit_case](listing/04C000.lst#L886) | D4 bit scan | `$023526` | 0–7 | upper guard at `$04CBFC` | 8 | – |
| [copy_bit_case](listing/04C000.lst#L933) | D4 bit copy | `$023546` | 0–7 | upper guard at `$04CC76` | 8 | – |
| [select_14_at_4d5ba](listing/04C000.lst#L1564) | A380 group $14 | `$023496` | 0–4 | layout | 5 | – |
| [select_13_at_4d65c](listing/04C000.lst#L1623) | A380 group $13 | `$0234AA` | 0–4 | layout | 5 | – |
| [select_13_at_4d682](listing/04C000.lst#L1646) | A380 group $13 | `$0234BE` | 0–4 | layout | 5 | – |
| [select_13_at_4d6d6](listing/04C000.lst#L1679) | A380 group $13 | `$0234D2` | 0–4 | layout | 5 | – |
| [select_test_a_second](listing/04C000.lst#L2055) | $A380[D1] first test | `$023692` | 0–4 | layout | 5 | – |
| [select_test_b_second](listing/04C000.lst#L2081) | D0.B second test | `$0236A6` | 0–4 | layout | 5 | – |
| [select_test_c_second](listing/04C000.lst#L2106) | D0.B third test | `$0236BA` | 0–4 | layout | 5 | – |
| [select_10_at_4e0e4](listing/04C000.lst#L2531) | A380 group $10 | `$0235A2` | 0–4 | layout | 5 | – |
| [select_10_at_4e1b0](listing/04C000.lst#L2597) | A380 group $10 | `$0235B6` | 0–4 | layout | 5 | – |
| [select_10_at_4e1d6](listing/04C000.lst#L2621) | A380 group $10 | `$0235CA` | 0–4 | layout | 5 | – |
| [select_11_at_4e2b6](listing/04C000.lst#L2700) | A380 group $11 | `$0207C2` | 0–4 | layout | 5 | – |
| [select_11_at_4e382](listing/04C000.lst#L2766) | A380 group $11 | `$0207D6` | 0–4 | layout | 5 | – |
| [select_11_at_4e3a8](listing/04C000.lst#L2790) | A380 group $11 | `$0207EA` | 0–4 | layout | 5 | – |
| [dispatch_9d55](listing/04C000.lst#L2848) | $9D55 | `$0239A2` | 0–7 | layout | 4 | 0, 1 |
| [translate_input_report](listing/04C000.lst#L3343) | $ADC6 changed code | `$023922` | 0–7 | producer | 8 | 5 |
| [dispatch_9f93](listing/058000.lst#L903) | $9F93 | `$023A3E` | 0–6 | layout | 7 | 0 |
| [dispatch_d1_5a52a](listing/058000.lst#L2386) | D1.B | `$023AF8` | 0–4 | upper guard at `$05A51C` | 5 | 0 |
| [decode_input_pattern](listing/05C000.lst#L299) | Packed $ADC8 through $ADCB | `$023768` | 3–15 | lower guard + producer at `$05C44E` | 8 | 15 |
| [dispatch_d0_5c60a](listing/05C000.lst#L398) | D0.B argument | `$023962` | 0–7 | layout | 4 | 0, 1 |
| [dispatch_a359](listing/05C000.lst#L3077) | $A359 | `$023A22` | 0–6 | layout | 6 | 0 |
| [dispatch_d0_5f1e4](listing/05C000.lst#L3108) | D0.B argument | `$023A02` | 0–7 | layout | 5 | 0, 1 |

## Five-way selections

Twenty-five local jump tables reuse four sets of MOVEQ constants. The group name is the hexadecimal constant for index zero. Each column shows the first immediate loaded on that path. The enclosing checks read a selector from the A380 array. Its physical meaning is open.

| Group | Index 0 | 1 | 2 | 3 | 4 | Sites |
|---|---|---|---|---|---|---|
| `$10` | `$10` | `$15` | `$19` | `$1D` | `$22` | [`04980E`](listing/048000.lst#L1391), [`04C4DA`](listing/04C000.lst#L248), [`04C502`](listing/04C000.lst#L271), [`04C556`](listing/04C000.lst#L304), [`04DB5E`](listing/04C000.lst#L2081), [`04E0E4`](listing/04C000.lst#L2531), [`04E1B0`](listing/04C000.lst#L2597), [`04E1D6`](listing/04C000.lst#L2621) |
| `$11` | `$11` | `$16` | `$1A` | `$1E` | `$23` | [`049844`](listing/048000.lst#L1417), [`04CAD4`](listing/04C000.lst#L761), [`04CAFC`](listing/04C000.lst#L784), [`04CB50`](listing/04C000.lst#L817), [`04DB8C`](listing/04C000.lst#L2106), [`04E2B6`](listing/04C000.lst#L2700), [`04E382`](listing/04C000.lst#L2766), [`04E3A8`](listing/04C000.lst#L2790) |
| `$13` | `$13` | `$17` | `$1B` | `$20` | `$24` | [`0497D8`](listing/048000.lst#L1364), [`04D65C`](listing/04C000.lst#L1623), [`04D682`](listing/04C000.lst#L1646), [`04D6D6`](listing/04C000.lst#L1679), [`04DB30`](listing/04C000.lst#L2055) |
| `$14` | `$14` | `$18` | `$1C` | `$21` | `$25` | [`0498C4`](listing/048000.lst#L1456), [`0498F8`](listing/048000.lst#L1485), [`049930`](listing/048000.lst#L1510), [`04D5BA`](listing/04C000.lst#L1564) |

## State byte AE2A

The first switch accepts indices 0 through 15. It can change the state before the second switch reloads it. Stores at `$034A00` and `$0346C2` write 16 and 17. These fit the second table. Both instructions were static in this replay.

Each row pairs the two selectors within one invocation. The function may also change the state before the first jump.

| First index | Second index | Visits |
|---:|---:|---:|
| 0 | 0 | 24 |
| 0 | 2 | 1 |
| 2 | 2 | 81 |
| 2 | 3 | 1 |
| 3 | 3 | 21 |

## Reading the evidence

An upper guard uses an unsigned comparison and BHI. A lower guard uses BCS. A producer limit comes from the four-bit packer or the eight codes it returns. Layout means the run of local case pointers ends at another table, unrelated data or another routine's targets. Layout boundaries are provisional. They do not prove a runtime limit or the reachability of every case.

The load at `$02966E` uses base `$02371E`, which is the last slot of the preceding switch. Index 1 starts at `$023722`. At `$05C454` the first index is 3, so the slots start at `$023774`. The earlier bytes are excluded from that switch. The two groups starting at `$023008` and `$023692` split into six and three five-slot tables respectively. Each has its own load and jump.

A single case body can serve several indices. Counts come from the selected register at the jump, checked against the loaded address register and next PC. A recorded target by itself would overstate the number of observed indices.
