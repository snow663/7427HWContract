# OS 16263425 · listing index

Select a symbol to open its definition. Each listing uses file addresses and shows instruction width in bytes. **R** marks an instruction reached in the 512-round quiet replay. **S** marks static decoding only. A named interface without a listing has an established role and no body in this pass.

[Method and limits](README.md) · [All entry points](entries.csv) · [Calls](calls.csv) · [Indexed jumps](switches.md) · [Input path](inputs.md) · [Grids](grids.csv) · [Checked routines](frames.csv) · [Table instructions](tables.csv) · [Task frames](tasks.csv)

## Listings

| Window | First PC | Last PC | Instructions | Reached | Code bytes |
|---|---|---|---:|---:|---:|
| [000000.lst](listing/000000.lst) | `$000800` | `$00209A` | 262 | 66 | 936 |
| [020000.lst](listing/020000.lst) | `$0207FE` | `$020872` | 21 | 19 | 118 |
| [024000.lst](listing/024000.lst) | `$0256D4` | `$027FFC` | 1,781 | 509 | 6,262 |
| [028000.lst](listing/028000.lst) | `$028000` | `$02BFFE` | 3,480 | 675 | 13,272 |
| [02C000.lst](listing/02C000.lst) | `$02C002` | `$02FFFC` | 4,074 | 1,320 | 14,194 |
| [030000.lst](listing/030000.lst) | `$030002` | `$033DCE` | 3,375 | 840 | 11,886 |
| [034000.lst](listing/034000.lst) | `$0344C2` | `$037DE8` | 3,096 | 767 | 11,418 |
| [038000.lst](listing/038000.lst) | `$0383CE` | `$03BFFE` | 3,104 | 932 | 11,208 |
| [03C000.lst](listing/03C000.lst) | `$03C002` | `$03FD1A` | 1,958 | 490 | 6,940 |
| [040000.lst](listing/040000.lst) | `$040AF6` | `$043FFE` | 2,846 | 977 | 10,388 |
| [044000.lst](listing/044000.lst) | `$044002` | `$047FEE` | 2,814 | 768 | 10,272 |
| [048000.lst](listing/048000.lst) | `$04825E` | `$04BFFC` | 3,229 | 799 | 11,902 |
| [04C000.lst](listing/04C000.lst) | `$04C000` | `$04FFFC` | 3,350 | 939 | 12,330 |
| [050000.lst](listing/050000.lst) | `$050004` | `$053FFC` | 3,278 | 1,288 | 12,280 |
| [054000.lst](listing/054000.lst) | `$054000` | `$057FFC` | 2,603 | 848 | 9,312 |
| [058000.lst](listing/058000.lst) | `$058000` | `$05BFB8` | 2,869 | 1,416 | 10,474 |
| [05C000.lst](listing/05C000.lst) | `$05C070` | `$05FF32` | 3,257 | 1,667 | 11,848 |
| [060000.lst](listing/060000.lst) | `$060018` | `$063FFA` | 2,953 | 1,994 | 10,868 |
| [064000.lst](listing/064000.lst) | `$064000` | `$066F12` | 2,359 | 1,976 | 8,824 |

## Boot

| Address | Name | Evidence | Role |
|---|---|---|---|
| `$000800` | [reset_entry](listing/000000.lst#L7) | Round 0 | Initial supervisor entry from slot 1 |
| `$0008B0` | [boot_enter_app](listing/000000.lst#L55) | Round 0 | Transfer to the application startup code |
| `$000A36` | [boot_divide_zero](listing/000000.lst#L61) | Static | Set bit 1 of the saved SR before returning |
| `$000A50` | [boot_default_exception](listing/000000.lst#L69) | Static | Reset instruction then jump back to reset entry |
| `$0016DC` | [boot_io_init](listing/000000.lst#L242) | Static | Copy hardware initialization tables |
| `$001AF0` | [boot_check_segments](listing/000000.lst#L292) | Round 0 | Check seven segment numbers and 16 bit sums |
| `$001B06` | [boot_sum_loop](listing/000000.lst#L305) | Round 0 | Service watchdog periodically while summing words |
| `$001B2C` | [boot_get_bounds](listing/000000.lst#L327) | Round 0 | Read the start and inclusive end of a directory entry |
| `$0207FE` | [return_stub](listing/020000.lst#L7) | Round 1 | Single RTS immediately before application entry |
| `$020800` | [application_start](listing/020000.lst#L11) | Round 0 | Reload A7 and install the application vector base |
| `$02084E` | [install_app_vbr](listing/020000.lst#L25) | Round 0 | Use the address of the second vector table |
| `$042542` | [init_application](listing/040000.lst#L1954) | Round 0 | Initialize the application hardware and task state |
| `$04E5DE` | [init_tpu](listing/04C000.lst#L2990) | Round 0 | Initialize TPU parameters and submit host requests |
| `$04E77C` | [wait_tpu](listing/04C000.lst#L3076) | Round 0 | Poll the paired TPU host request registers |
| `$04FF5C` | [init_chip_selects](listing/04C000.lst#L4087) | Round 0 | Set up application bus and memory registers |
| `$0651F8` | [service_watchdogs](listing/064000.lst#L1190) | Round 7 | Write watchdog sequence and toggle board outputs |
| `$066344` | [startup_optional_call](listing/064000.lst#L2365) | Round 0 | Startup call selected by the nonzero word at 023BBE |

## Checks

| Address | Name | Evidence | Role |
|---|---|---|---|
| `$05E500` | [check_app_segments](listing/05C000.lst#L2361) | Round 79 | Loop over the application start and length pairs |
| `$05E528` | [call_segment_sum](listing/05C000.lst#L2375) | Round 79 | A0 carries the start and D0 the byte length |
| `$064600` | [sum_words_unrolled](listing/064000.lst#L408) | Round 79 | Sum groups of eight words then handle the remainder |

## Events

| Address | Name | Evidence | Role |
|---|---|---|---|
| `$061BDE` | [mark_item_pending](listing/060000.lst#L1437) | Round 15 | Set an indexed pending bit and increment a saturating count only on first set |
| `$061C1C` | [set_new_pending_bit](listing/060000.lst#L1462) | Round 15 | Set a bit within the eight-byte map starting at B3A6 |

## IRQ

| Address | Name | Evidence | Role |
|---|---|---|---|
| `$0500F2` | [periodic_interrupt_body](listing/050000.lst#L39) | Round 1 | Body called by the periodic interrupt stub |
| `$056B4E` | [irq_periodic](listing/054000.lst#L1878) | Round 1 | Application slot 66 periodic interrupt |
| `$056B7E` | [irq_tpu7](listing/054000.lst#L1895) | Round 1 | Slot 87 loads the channel 7 callback |
| `$056B90` | [irq_tpu10](listing/054000.lst#L1903) | Static | Slot 90 loads the channel 10 callback |
| `$056BB4` | [irq_return_only](listing/054000.lst#L1919) | Static | Slot 88 goes straight to RTE |
| `$056BC6` | [dispatch_irq](listing/054000.lst#L1930) | Round 0 | Shared context handling and indirect call through A0 |
| `$056C20` | [app_divide_zero](listing/054000.lst#L1961) | Static | Set bit 1 in the stacked SR and return |
| `$056C2E` | [app_default_exception](listing/054000.lst#L1969) | Static | Reset instruction then jump to application startup |
| `$0614B0` | [tpu10_callback](listing/060000.lst#L1061) | Static | Handle channel 10 and clear the corresponding flag |
| `$065CB4` | [tpu7_callback](listing/064000.lst#L1837) | Round 0 | Notify scheduler and acknowledge channel 7 |

## Indexed jumps

| Address | Name | Evidence | Role |
|---|---|---|---|
| `$029192` | [select_d2_case](listing/028000.lst#L1485) | Static | D2.B selects a local case via D2.W and A2 |
| `$029676` | [select_a4f7_case](listing/028000.lst#L1874) | Round 15 | $A4F7 selects a local case via D0.W and A2 |
| `$02B3A0` | [dispatch_descriptor](listing/028000.lst#L3298) | Round 3 | Descriptor byte +4 selects a local case via D3.W and A1 |
| `$02E340` | [dispatch_98e0](listing/02C000.lst#L3058) | Static | $98E0 selects a local case via D1.W and A2 |
| `$031B4A` | [dispatch_bea7](listing/030000.lst#L1033) | Round 7 | $BEA7 selects a local case via D3.W and A2 |
| `$0331C6` | [dispatch_a408_first](listing/030000.lst#L2942) | Round 1 | $A408 selects a local case via D2.W and A2 |
| `$03327C` | [dispatch_a408_second](listing/030000.lst#L3012) | Round 1 | $A408 reloaded selects a local case via D3.W and A2 |
| `$034530` | [dispatch_ae2a_update](listing/034000.lst#L43) | Round 3 | $AE2A before update selects a local case via D0.W and A2 |
| `$034A7C` | [dispatch_ae2a_result](listing/034000.lst#L447) | Round 3 | $AE2A after update selects a local case via D0.W and A2 |
| `$0394A2` | [dispatch_a4fd](listing/038000.lst#L1473) | Round 15 | $A4FD selects a local case via D1.W and A2 |
| `$042020` | [dispatch_aeb0](listing/040000.lst#L1520) | Static | $AEB0 selects a local case via D5.W and A2 |
| `$048746` | [select_aa58_case](listing/048000.lst#L372) | Round 0 | D0.B argument selects a local case via D0.W and A2 |
| `$0490F6` | [dispatch_local_490f6](listing/048000.lst#L989) | Static | Local byte at A6-2 selects a local case via D3.W and A2 |
| `$0497D8` | [select_test_a_first](listing/048000.lst#L1364) | Static | $A380[D1] first test selects a local case via D3.W and A2 |
| `$04980E` | [select_test_b_first](listing/048000.lst#L1391) | Static | D0.B second test selects a local case via D3.W and A2 |
| `$049844` | [select_test_c_first](listing/048000.lst#L1417) | Static | D0.B third test selects a local case via D0.W and A2 |
| `$0498C4` | [select_result_d_first](listing/048000.lst#L1456) | Static | D2.B first result selects a local case via D2.W and A2 |
| `$0498F8` | [select_result_d_alt](listing/048000.lst#L1485) | Static | D2.B alternate result selects a local case via D3.W and A2 |
| `$049930` | [select_result_d_again](listing/048000.lst#L1510) | Static | D2.B final result selects a local case via D2.W and A2 |
| `$04C4DA` | [select_10_at_4c4da](listing/04C000.lst#L248) | Static | Five-way selection starting with $10 via D5.W and A2 |
| `$04C502` | [select_10_at_4c502](listing/04C000.lst#L271) | Static | Five-way selection starting with $10 via D2.W and A2 |
| `$04C556` | [select_10_at_4c556](listing/04C000.lst#L304) | Static | Five-way selection starting with $10 via D2.W and A2 |
| `$04CAD4` | [select_11_at_4cad4](listing/04C000.lst#L761) | Static | Five-way selection starting with $11 via D2.W and A2 |
| `$04CAFC` | [select_11_at_4cafc](listing/04C000.lst#L784) | Static | Five-way selection starting with $11 via D0.W and A2 |
| `$04CB50` | [select_11_at_4cb50](listing/04C000.lst#L817) | Static | Five-way selection starting with $11 via D0.W and A2 |
| `$04CC0A` | [scan_bit_case](listing/04C000.lst#L886) | Static | D4 bit scan selects a local case via D4.W and A2 |
| `$04CC84` | [copy_bit_case](listing/04C000.lst#L933) | Static | D4 bit copy selects a local case via D4.W and A2 |
| `$04D5BA` | [select_14_at_4d5ba](listing/04C000.lst#L1564) | Static | Five-way selection starting with $14 via D3.W and A0 |
| `$04D65C` | [select_13_at_4d65c](listing/04C000.lst#L1623) | Static | Five-way selection starting with $13 via D3.W and A2 |
| `$04D682` | [select_13_at_4d682](listing/04C000.lst#L1646) | Static | Five-way selection starting with $13 via D2.W and A2 |
| `$04D6D6` | [select_13_at_4d6d6](listing/04C000.lst#L1679) | Static | Five-way selection starting with $13 via D2.W and A2 |
| `$04DB30` | [select_test_a_second](listing/04C000.lst#L2055) | Static | $A380[D1] first test selects a local case via D4.W and A2 |
| `$04DB5E` | [select_test_b_second](listing/04C000.lst#L2081) | Static | D0.B second test selects a local case via D4.W and A2 |
| `$04DB8C` | [select_test_c_second](listing/04C000.lst#L2106) | Static | D0.B third test selects a local case via D0.W and A2 |
| `$04E0E4` | [select_10_at_4e0e4](listing/04C000.lst#L2531) | Static | Five-way selection starting with $10 via D4.W and A0 |
| `$04E1B0` | [select_10_at_4e1b0](listing/04C000.lst#L2597) | Static | Five-way selection starting with $10 via D2.W and A2 |
| `$04E1D6` | [select_10_at_4e1d6](listing/04C000.lst#L2621) | Static | Five-way selection starting with $10 via D2.W and A2 |
| `$04E2B6` | [select_11_at_4e2b6](listing/04C000.lst#L2700) | Static | Five-way selection starting with $11 via D4.W and A0 |
| `$04E382` | [select_11_at_4e382](listing/04C000.lst#L2766) | Static | Five-way selection starting with $11 via D2.W and A2 |
| `$04E3A8` | [select_11_at_4e3a8](listing/04C000.lst#L2790) | Static | Five-way selection starting with $11 via D2.W and A2 |
| `$04E44E` | [dispatch_9d55](listing/04C000.lst#L2848) | Round 0 | $9D55 selects a local case via D1.W and A2 |
| `$04EAC2` | [translate_input_report](listing/04C000.lst#L3343) | Round 15 | $ADC6 changed code selects a local case via D0.W and A2 |
| `$058CF6` | [dispatch_9f93](listing/058000.lst#L903) | Round 0 | $9F93 selects a local case via D3.W and A2 |
| `$05A52A` | [dispatch_d1_5a52a](listing/058000.lst#L2386) | Round 15 | D1.B selects a local case via D1.W and A2 |
| `$05C45C` | [decode_input_pattern](listing/05C000.lst#L299) | Round 3 | Packed $ADC8 through $ADCB selects a local case via D3.W and A2 |
| `$05C60A` | [dispatch_d0_5c60a](listing/05C000.lst#L398) | Round 0 | D0.B argument selects a local case via D0.W and A2 |
| `$05F18C` | [dispatch_a359](listing/05C000.lst#L3077) | Round 3 | $A359 selects a local case via D3.W and A2 |
| `$05F1E4` | [dispatch_d0_5f1e4](listing/05C000.lst#L3108) | Round 0 | D0.B argument selects a local case via D0.W and A2 |

## Inputs

| Address | Name | Evidence | Role |
|---|---|---|---|
| `$04CBAE` | [scan_b785_b786](listing/04C000.lst#L856) | Round 15 | Scan eight bits spanning B785 and B786 using two matching jump tables |
| `$04E968` | [update_change_reports](listing/04C000.lst#L3226) | Round 1 | Check several report fields against previous values and elapsed ticks |
| `$04EA94` | [check_input_report_time](listing/04C000.lst#L3326) | Round 1 | Compare elapsed ticks since A4BE against the word at 00EFE8 |
| `$04EAAA` | [check_input_change](listing/04C000.lst#L3334) | Round 15 | Compare the decoded code with A4C0 |
| `$04EAE2` | [store_input_report](listing/04C000.lst#L3370) | Round 15 | Store a translated byte and mark pending item 4 |
| `$05C3EE` | [pack_input_code](listing/05C000.lst#L261) | Round 1 | Pack four accepted inputs and write the decoded code at ADC6 |
| `$05C496` | [clear_input_code](listing/05C000.lst#L324) | Round 1 | Use zero for all nine unassigned patterns |
| `$05F842` | [sample_c000_inputs](listing/05C000.lst#L3519) | Round 0 | Invert four input levels and accept consecutive equal samples per bit |
| `$05F876` | [filter_c000_inputs](listing/05C000.lst#L3542) | Round 0 | Compare channels against ADCC through ADCF and update four accepted bytes |
| `$0661E6` | [run_change_reports](listing/064000.lst#L2208) | Round 1 | Call 051690 and the change-report routine from the two-tick job |

## Interpolation

| Address | Name | Evidence | Role |
|---|---|---|---|
| `$025A66` | [blend_selected_byte_grid](listing/024000.lst#L329) | Round 1 | Select CB5A or CA1A on different branches with a 20 byte stride |
| `$02C4CA` | [blend_to_ab5e](listing/02C000.lst#L452) | Round 3 | Interpolate a word grid at stride 30 and store the result at AB5E |
| `$055420` | [grid_fba0_to_a6c6](listing/054000.lst#L781) | Round 7 | Use the shared 17 word stride and copy the result through D1 to A6C6 |
| `$05EA1C` | [grid_fba0_to_a6c0](listing/05C000.lst#L2669) | Round 7 | Use the shared 17 word stride and store the result at A6C0 |
| `$0618E6` | [grid_fba0_to_a6c4](listing/060000.lst#L1314) | Round 7 | Use the shared 17 word stride and store the result at A6C4 |
| `$062538` | [blend_incoming_grid](listing/060000.lst#L1994) | Round 11 | Use A0 from the caller and a 34 byte stride for a signed grid |
| `$065300` | [interpolate_s16_grid](listing/064000.lst#L1230) | Round 1 | Blend two rows of signed words using D0 and D1 as coordinates |
| `$06536C` | [interpolate_u16_grid](listing/064000.lst#L1263) | Round 0 | Blend two rows of unsigned words with a byte stride in D2 |
| `$065588` | [interpolate_u8_grid](listing/064000.lst#L1428) | Round 1 | Blend two rows of unsigned bytes with a byte stride in D2 |

## Messages

| Address | Name | Evidence | Role |
|---|---|---|---|
| `$023BE8` | dispatch_service | Interface | Service dispatcher referenced in readback.md |
| `$024B5E` | report_identifier | Interface | Identifier service entry |
| `$024CD0` | select_os_id | Interface | OS identifier selector |
| `$03B1A8` | format_identifier | Interface | Stage the identifier report |
| `$0637A0` | [copy_metadata](listing/060000.lst#L3190) | Static | Wait for metadata and copy fourteen words |

## QSPI

| Address | Name | Evidence | Role |
|---|---|---|---|
| `$0016F6` | [boot_qsm_copy](listing/000000.lst#L252) | Static | Copy sixteen QSM words by postincrement |
| `$056BB6` | [irq_qspi](listing/054000.lst#L1923) | Round 0 | Slot 65 loads the QSPI callback |
| `$05EB86` | [qspi_irq_callback](listing/05C000.lst#L2788) | Round 0 | Finish a descriptor and service another if queued |
| `$05EC0E` | [qspi_start](listing/05C000.lst#L2831) | Round 0 | Load queue RAM and configuration then set SPE |
| `$063104` | [qsm_init](listing/060000.lst#L2726) | Round 0 | Initialize QSM and leave both SCI directions disabled |
| `$063B3E` | [qspi_submit_a](listing/060000.lst#L3411) | Round 0 | Start immediately or append at the tail |
| `$063B76` | [qspi_submit_b](listing/060000.lst#L3433) | Static | Start immediately or insert at the head |
| `$066294` | [copy_word_low_bytes](listing/064000.lst#L2263) | Round 0 | DBRA entry to copy only the low byte of each word |
| `$0662B6` | [copy_words](listing/064000.lst#L2281) | Round 0 | DBRA entry to copy full words |

## State

| Address | Name | Evidence | Role |
|---|---|---|---|
| `$0344C2` | [step_ae2a](listing/034000.lst#L7) | Round 3 | Update AE2A then select a second path using the reloaded byte |
| `$049752` | [check_a380_group_one](listing/048000.lst#L1329) | Round 159 | First group of five-way selections from A380 indexed by D1 |
| `$04C3B2` | [check_9dca_group](listing/04C000.lst#L160) | Static | Compare the 9DCA counters against A426 limits and select group $10 |
| `$04C9B2` | [check_9dda_group](listing/04C000.lst#L675) | Static | Compare the 9DDA counters against A440 limits and select group $11 |
| `$04D554` | [check_9db2_group](listing/04C000.lst#L1523) | Static | Test A380 entries and compare 9DB2 counters against A410 limits |
| `$04DAEC` | [check_a380_group_two](listing/04C000.lst#L2035) | Round 159 | Repeat three five-way tests using the A380 selector |
| `$04E072` | [check_9f5c_group](listing/04C000.lst#L2494) | Static | Compare the 9F5C counters against A458 limits and select group $10 |
| `$04E246` | [check_a3b1_group](listing/04C000.lst#L2663) | Static | Check the A3B1 entries at stride eight and select group $11 |
| `$0651D2` | [run_five_checks](listing/064000.lst#L1178) | Round 15 | Call five related checks when 9E00 is clear |

## Tasks

| Address | Name | Evidence | Role |
|---|---|---|---|
| `$02B372` | [descriptor_worker](listing/028000.lst#L3283) | Round 0 | Dequeue a descriptor and dispatch by its selector |
| `$037800` | [work_16_ticks](listing/034000.lst#L3228) | Round 15 | First job after the 16 tick wait |
| `$04825E` | [work_2_ticks](listing/048000.lst#L7) | Round 1 | First job after the 2 tick wait |
| `$0539FA` | [work_1_tick](listing/050000.lst#L3495) | Round 0 | First job after the 1 tick wait |
| `$056B1E` | [swap_context](listing/054000.lst#L1852) | Round 0 | Save the current stack and resume the selected context |
| `$056B36` | [trap7_swap](listing/054000.lst#L1866) | Static | Trap 7 stack exchange returning through RTE |
| `$058ECC` | [work_4_ticks](listing/058000.lst#L1069) | Round 3 | Four tick job containing the transmit service call |
| `$05C962` | [work_160_ticks](listing/05C000.lst#L627) | Round 159 | First job after the 160 tick wait |
| `$05E470` | [work_8_ticks](listing/05C000.lst#L2319) | Round 7 | First job after the 8 tick wait |
| `$05F0CE` | [work_80_ticks](listing/05C000.lst#L3025) | Round 79 | Periodic job containing the segment check |
| `$0601E0` | [start_descriptor_worker](listing/060000.lst#L77) | Round 0 | Create and queue the descriptor worker |
| `$061630` | [arm_periodic_task](listing/060000.lst#L1159) | Round 0 | Associate a wait object and interval with a task |
| `$06185C` | [signal_and_schedule](listing/060000.lst#L1266) | Round 1 | Post an event and consider a task switch |
| `$0627F0` | [wait_event](listing/060000.lst#L2089) | Round 0 | Decrement the count and block when it goes negative |
| `$062916` | [make_ready](listing/060000.lst#L2192) | Round 0 | Set state 2 and insert into the ready list |
| `$062C2E` | [arm_timer](listing/060000.lst#L2398) | Round 0 | Put delay and optional repeat interval in a timer node |
| `$062CBC` | [wait_periodic](listing/060000.lst#L2444) | Round 0 | Wait used in each of the seven periodic worker loops |
| `$063080` | [scheduler_loop](listing/060000.lst#L2688) | Round 0 | Select the ready task or enter idle |
| `$06320C` | [start_rx_worker](listing/060000.lst#L2807) | Round 0 | Create the RX worker and publish its task object |
| `$06340A` | [start_scheduler](listing/060000.lst#L2935) | Round 0 | Install the last two workers and enter the scheduler |
| `$063CC6` | [signal_event](listing/060000.lst#L3529) | Round 0 | Increment the event count and release a waiter |
| `$063CFE` | [queue_pop](listing/060000.lst#L3551) | Round 0 | Take the head descriptor and repair an empty tail |
| `$063D36` | [wait_delay](listing/060000.lst#L3571) | Round 3 | Arm a one shot timer and wait on its event |
| `$063E14` | [queue_append](listing/060000.lst#L3644) | Round 1 | Link the descriptor at the queue tail |
| `$063FC4` | [queue_prepend](listing/060000.lst#L3726) | Static | Link the descriptor at the queue head |
| `$06491A` | [event_99b4_loop](listing/064000.lst#L592) | Round 0 | Wait on the event at FF99B4 then call the job |
| `$064ADC` | [worker_16_loop](listing/064000.lst#L697) | Round 0 | Wait on FFA0C8 before the first job |
| `$064E64` | [init_task_frame](listing/064000.lst#L945) | Round 0 | Build a ten byte initial frame and initialize its task object |
| `$0653B4` | [scheduler_idle](listing/064000.lst#L1295) | Round 0 | Record idle state and unmask interrupts |
| `$06598A` | [insert_ordered](listing/064000.lst#L1667) | Round 0 | Insert a node in descending order of byte 9 |
| `$065AB2` | [worker_160_loop](listing/064000.lst#L1729) | Round 0 | Wait on FFA0D4 then run the 160 tick job |
| `$065ACE` | [worker_2_loop](listing/064000.lst#L1740) | Round 0 | Wait on FFA0B6 then run the 2 tick job |
| `$065B06` | [worker_4_loop](listing/064000.lst#L1753) | Round 0 | Wait on FFA0BC then run the 4 tick job |
| `$065B5A` | [worker_8_loop](listing/064000.lst#L1774) | Round 0 | Wait on FFA0C2 then run the 8 tick job |
| `$065B76` | [worker_1_loop](listing/064000.lst#L1785) | Round 0 | Wait on FFA0B0 then run the 1 tick job |
| `$065B92` | [worker_80_loop](listing/064000.lst#L1796) | Round 0 | Wait on FFA0CE then run the 80 tick job |
| `$06602E` | [task_1_tick](listing/064000.lst#L2085) | Round 0 | Clear channel 7 flag and enter the 1 tick loop |
| `$066202` | [task_event_99b4](listing/064000.lst#L2219) | Round 0 | Clear channel 10 flag and enter the FF99B4 loop |
| `$0662A4` | [task_16_ticks](listing/064000.lst#L2270) | Round 0 | Entry wrapper for the 16 tick worker |
| `$0662BC` | [task_2_ticks](listing/064000.lst#L2286) | Round 0 | Entry wrapper for the 2 tick worker |
| `$0662C4` | [task_4_ticks](listing/064000.lst#L2291) | Round 0 | Entry wrapper for the 4 tick worker |
| `$0662CC` | [task_160_ticks](listing/064000.lst#L2296) | Round 0 | Entry wrapper for the 160 tick worker |
| `$0662FC` | [task_80_ticks](listing/064000.lst#L2321) | Round 0 | Entry wrapper for the 80 tick worker |
| `$066314` | [task_8_ticks](listing/064000.lst#L2334) | Round 0 | Entry wrapper for the 8 tick worker |
| `$066D58` | [periodic_task_setup](listing/064000.lst#L3040) | Round 0 | Install seven periodic task frames and timer events |
| `$066ED8` | [event_task_setup](listing/064000.lst#L3132) | Round 0 | Install the event task before returning from initialization |

## VPW

| Address | Name | Evidence | Role |
|---|---|---|---|
| `$0005DE` | boot_class3 | Interface | Boot status class 3 path |
| `$001396` | [boot_irq_vpw](listing/000000.lst#L76) | Static | Boot level 1 autovector |
| `$00147C` | [boot_receive](listing/000000.lst#L157) | Static | Consume status and data into a boot receive record |
| `$001556` | boot_stream | Interface | Boot pending output service |
| `$001992` | boot_record_consumer | Interface | Boot receive record consumer |
| `$00208E` | [boot_status](listing/000000.lst#L341) | Static | Read a status byte with the interrupt mask raised |
| `$0399D2` | [consume_records](listing/038000.lst#L1913) | Static | Process length prefixed messages on the application queue |
| `$039ED0` | [rx_advance](listing/038000.lst#L2066) | Static | Advance reader by length plus one and test for wrap |
| `$049BC0` | [vpw_irq_callback](listing/048000.lst#L1776) | Static | Port callback reached through application slot 25 |
| `$051F84` | [drain_events](listing/050000.lst#L1798) | Static | Read port events and publish complete receive records |
| `$056BA2` | [irq_vpw](listing/054000.lst#L1911) | Static | Slot 25 loads the VPW callback |
| `$058114` | [schedule_tx](listing/058000.lst#L18) | Round 3 | Choose pending message output |
| `$058BEE` | [read_event](listing/058000.lst#L819) | Static | Convert port status and word into an event |
| `$058F50` | [call_message_service](listing/058000.lst#L1101) | Round 3 | Periodic call into the three part message service |
| `$05CF5C` | [message_init](listing/05C000.lst#L1097) | Round 0 | Set up the application port and receive queue |
| `$05CFAC` | [rx_ring_init](listing/05C000.lst#L1117) | Round 0 | Clear thirty words and initialize the three cursors |
| `$05DFE4` | stream_tx | Interface | Existing transmit stream interface |
| `$05E078` | [build_message](listing/05C000.lst#L2080) | Round 7 | Stage a header and call the payload formatter |
| `$05F654` | [status_flags](listing/05C000.lst#L3338) | Round 15 | Map port status into software flags |
| `$061510` | [stage_byte](listing/060000.lst#L1097) | Round 7 | Transmit the preceding byte and hold D0.B |
| `$0639AA` | [port_control_1803](listing/060000.lst#L3357) | Static | Issue the 1803 control word |
| `$063C1E` | [port_control_0300](listing/060000.lst#L3470) | Static | Issue the 0300 control word |
| `$0649D2` | [port_init](listing/064000.lst#L661) | Round 0 | Clear transmit state and issue the 1802 control word |
| `$064D92` | [finish_tx](listing/064000.lst#L892) | Round 7 | Send the held final byte with control 0C and clear phase |
| `$064E8E` | [port_control_2000](listing/064000.lst#L962) | Static | Issue the 2000 control word |
| `$065110` | [clear_tx](listing/064000.lst#L1163) | Static | Clear the transmit phase and issue the E000 control word |
| `$0654F8` | [port_control_4000](listing/064000.lst#L1396) | Static | Issue the 4000 control word |
| `$065EBC` | [rx_worker](listing/064000.lst#L1973) | Round 0 | Wait on FFB300 then call the message consumer |
| `$065FA2` | [message_service](listing/064000.lst#L2038) | Round 3 | Three calls with the transmit scheduler in the middle |
| `$0660A0` | [post_rx](listing/064000.lst#L2116) | Static | Post a receive notification to the waiting worker |
