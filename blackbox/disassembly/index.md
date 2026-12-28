# OS 16263425 · listing index

Select a symbol to open its definition. Each listing uses file addresses and shows instruction width in bytes. **R** marks an instruction reached in the 512-round quiet replay. **S** marks static decoding only. A named interface without a listing has an established role and no body in this pass.

[Method and limits](README.md) · [All entry points](entries.csv) · [Calls](calls.csv) · [Computed jumps](jumps.csv) · [Table instructions](tables.csv) · [Task frames](tasks.csv)

## Listings

| Window | First PC | Last PC | Instructions | Reached | Code bytes |
|---|---|---|---:|---:|---:|
| [000000.lst](listing/000000.lst) | `$000800` | `$00209A` | 262 | 66 | 936 |
| [020000.lst](listing/020000.lst) | `$0207FE` | `$020872` | 21 | 19 | 118 |
| [024000.lst](listing/024000.lst) | `$0256D4` | `$027FFC` | 1,781 | 509 | 6,262 |
| [028000.lst](listing/028000.lst) | `$028000` | `$02BFFE` | 2,734 | 675 | 9,894 |
| [02C000.lst](listing/02C000.lst) | `$02C002` | `$02FFFC` | 3,983 | 1,320 | 13,824 |
| [030000.lst](listing/030000.lst) | `$030002` | `$033DCE` | 2,868 | 840 | 10,036 |
| [034000.lst](listing/034000.lst) | `$0344C2` | `$037DE8` | 2,842 | 767 | 10,448 |
| [038000.lst](listing/038000.lst) | `$0383CE` | `$03BFFE` | 3,088 | 932 | 11,154 |
| [03C000.lst](listing/03C000.lst) | `$03C002` | `$03FD1A` | 1,958 | 490 | 6,940 |
| [040000.lst](listing/040000.lst) | `$040AF6` | `$043FFE` | 2,026 | 977 | 7,500 |
| [044000.lst](listing/044000.lst) | `$044002` | `$047FEE` | 1,915 | 768 | 6,836 |
| [048000.lst](listing/048000.lst) | `$04825E` | `$04BFFC` | 2,561 | 799 | 9,378 |
| [04C000.lst](listing/04C000.lst) | `$04C000` | `$04FFFC` | 2,226 | 939 | 8,276 |
| [050000.lst](listing/050000.lst) | `$050004` | `$053FFC` | 2,786 | 1,288 | 10,442 |
| [054000.lst](listing/054000.lst) | `$054000` | `$057FFC` | 2,024 | 848 | 7,210 |
| [058000.lst](listing/058000.lst) | `$058000` | `$05BFB8` | 2,462 | 1,416 | 8,972 |
| [05C000.lst](listing/05C000.lst) | `$05C070` | `$05FDD6` | 2,740 | 1,667 | 10,020 |
| [060000.lst](listing/060000.lst) | `$060018` | `$063FFA` | 2,736 | 1,994 | 10,086 |
| [064000.lst](listing/064000.lst) | `$064000` | `$066F12` | 2,286 | 1,976 | 8,566 |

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
| `$042542` | [init_application](listing/040000.lst#L1290) | Round 0 | Initialize the application hardware and task state |
| `$04E5DE` | [init_tpu](listing/04C000.lst#L1541) | Round 0 | Initialize TPU parameters and submit host requests |
| `$04E77C` | [wait_tpu](listing/04C000.lst#L1627) | Round 0 | Poll the paired TPU host request registers |
| `$04FF5C` | [init_chip_selects](listing/04C000.lst#L2611) | Round 0 | Set up application bus and memory registers |
| `$0651F8` | [service_watchdogs](listing/064000.lst#L1129) | Round 7 | Write watchdog sequence and toggle board outputs |
| `$066344` | [startup_optional_call](listing/064000.lst#L2273) | Round 0 | Startup call selected by the nonzero word at 023BBE |

## Checks

| Address | Name | Evidence | Role |
|---|---|---|---|
| `$05E500` | [check_app_segments](listing/05C000.lst#L1961) | Round 79 | Loop over the application start and length pairs |
| `$05E528` | [call_segment_sum](listing/05C000.lst#L1975) | Round 79 | A0 carries the start and D0 the byte length |
| `$064600` | [sum_words_unrolled](listing/064000.lst#L386) | Round 79 | Sum groups of eight words then handle the remainder |

## IRQ

| Address | Name | Evidence | Role |
|---|---|---|---|
| `$0500F2` | [periodic_interrupt_body](listing/050000.lst#L39) | Round 1 | Body called by the periodic interrupt stub |
| `$056B4E` | [irq_periodic](listing/054000.lst#L1370) | Round 1 | Application slot 66 periodic interrupt |
| `$056B7E` | [irq_tpu7](listing/054000.lst#L1387) | Round 1 | Slot 87 loads the channel 7 callback |
| `$056B90` | [irq_tpu10](listing/054000.lst#L1395) | Static | Slot 90 loads the channel 10 callback |
| `$056BB4` | [irq_return_only](listing/054000.lst#L1411) | Static | Slot 88 goes straight to RTE |
| `$056BC6` | [dispatch_irq](listing/054000.lst#L1422) | Round 0 | Shared context handling and indirect call through A0 |
| `$056C20` | [app_divide_zero](listing/054000.lst#L1453) | Static | Set bit 1 in the stacked SR and return |
| `$056C2E` | [app_default_exception](listing/054000.lst#L1461) | Static | Reset instruction then jump to application startup |
| `$0614B0` | [tpu10_callback](listing/060000.lst#L917) | Static | Handle channel 10 and clear the corresponding flag |
| `$065CB4` | [tpu7_callback](listing/064000.lst#L1755) | Round 0 | Notify scheduler and acknowledge channel 7 |

## Messages

| Address | Name | Evidence | Role |
|---|---|---|---|
| `$023BE8` | dispatch_service | Interface | Service dispatcher referenced in readback.md |
| `$024B5E` | report_identifier | Interface | Identifier service entry |
| `$024CD0` | select_os_id | Interface | OS identifier selector |
| `$03B1A8` | format_identifier | Interface | Stage the identifier report |
| `$0637A0` | [copy_metadata](listing/060000.lst#L2957) | Static | Wait for metadata and copy fourteen words |

## QSPI

| Address | Name | Evidence | Role |
|---|---|---|---|
| `$0016F6` | [boot_qsm_copy](listing/000000.lst#L252) | Static | Copy sixteen QSM words by postincrement |
| `$056BB6` | [irq_qspi](listing/054000.lst#L1415) | Round 0 | Slot 65 loads the QSPI callback |
| `$05EB86` | [qspi_irq_callback](listing/05C000.lst#L2338) | Round 0 | Finish a descriptor and service another if queued |
| `$05EC0E` | [qspi_start](listing/05C000.lst#L2381) | Round 0 | Load queue RAM and configuration then set SPE |
| `$063104` | [qsm_init](listing/060000.lst#L2493) | Round 0 | Initialize QSM and leave both SCI directions disabled |
| `$063B3E` | [qspi_submit_a](listing/060000.lst#L3154) | Round 0 | Start immediately or append at the tail |
| `$063B76` | [qspi_submit_b](listing/060000.lst#L3176) | Static | Start immediately or insert at the head |
| `$066294` | [copy_word_low_bytes](listing/064000.lst#L2171) | Round 0 | DBRA entry to copy only the low byte of each word |
| `$0662B6` | [copy_words](listing/064000.lst#L2189) | Round 0 | DBRA entry to copy full words |

## Tasks

| Address | Name | Evidence | Role |
|---|---|---|---|
| `$02B372` | [descriptor_worker](listing/028000.lst#L3093) | Round 0 | Dequeue a descriptor and dispatch by its selector |
| `$037800` | [work_16_ticks](listing/034000.lst#L2937) | Round 15 | First job after the 16 tick wait |
| `$04825E` | [work_2_ticks](listing/048000.lst#L7) | Round 1 | First job after the 2 tick wait |
| `$0539FA` | [work_1_tick](listing/050000.lst#L2919) | Round 0 | First job after the 1 tick wait |
| `$056B1E` | [swap_context](listing/054000.lst#L1344) | Round 0 | Save the current stack and resume the selected context |
| `$056B36` | [trap7_swap](listing/054000.lst#L1358) | Static | Trap 7 stack exchange returning through RTE |
| `$058ECC` | [work_4_ticks](listing/058000.lst#L762) | Round 3 | Four tick job containing the transmit service call |
| `$05C962` | [work_160_ticks](listing/05C000.lst#L588) | Round 159 | First job after the 160 tick wait |
| `$05E470` | [work_8_ticks](listing/05C000.lst#L1919) | Round 7 | First job after the 8 tick wait |
| `$05F0CE` | [work_80_ticks](listing/05C000.lst#L2575) | Round 79 | Periodic job containing the segment check |
| `$0601E0` | [start_descriptor_worker](listing/060000.lst#L39) | Round 0 | Create and queue the descriptor worker |
| `$061630` | [arm_periodic_task](listing/060000.lst#L988) | Round 0 | Associate a wait object and interval with a task |
| `$06185C` | [signal_and_schedule](listing/060000.lst#L1095) | Round 1 | Post an event and consider a task switch |
| `$0627F0` | [wait_event](listing/060000.lst#L1908) | Round 0 | Decrement the count and block when it goes negative |
| `$062916` | [make_ready](listing/060000.lst#L1984) | Round 0 | Set state 2 and insert into the ready list |
| `$062C2E` | [arm_timer](listing/060000.lst#L2190) | Round 0 | Put delay and optional repeat interval in a timer node |
| `$062CBC` | [wait_periodic](listing/060000.lst#L2236) | Round 0 | Wait used in each of the seven periodic worker loops |
| `$063080` | [scheduler_loop](listing/060000.lst#L2455) | Round 0 | Select the ready task or enter idle |
| `$06320C` | [start_rx_worker](listing/060000.lst#L2574) | Round 0 | Create the RX worker and publish its task object |
| `$06340A` | [start_scheduler](listing/060000.lst#L2702) | Round 0 | Install the last two workers and enter the scheduler |
| `$063CC6` | [signal_event](listing/060000.lst#L3272) | Round 0 | Increment the event count and release a waiter |
| `$063CFE` | [queue_pop](listing/060000.lst#L3294) | Round 0 | Take the head descriptor and repair an empty tail |
| `$063D36` | [wait_delay](listing/060000.lst#L3314) | Round 3 | Arm a one shot timer and wait on its event |
| `$063E14` | [queue_append](listing/060000.lst#L3387) | Round 1 | Link the descriptor at the queue tail |
| `$063FC4` | [queue_prepend](listing/060000.lst#L3450) | Static | Link the descriptor at the queue head |
| `$06491A` | [event_99b4_loop](listing/064000.lst#L570) | Round 0 | Wait on the event at FF99B4 then call the job |
| `$064ADC` | [worker_16_loop](listing/064000.lst#L675) | Round 0 | Wait on FFA0C8 before the first job |
| `$064E64` | [init_task_frame](listing/064000.lst#L923) | Round 0 | Build a ten byte initial frame and initialize its task object |
| `$0653B4` | [scheduler_idle](listing/064000.lst#L1232) | Round 0 | Record idle state and unmask interrupts |
| `$06598A` | [insert_ordered](listing/064000.lst#L1585) | Round 0 | Insert a node in descending order of byte 9 |
| `$065AB2` | [worker_160_loop](listing/064000.lst#L1647) | Round 0 | Wait on FFA0D4 then run the 160 tick job |
| `$065ACE` | [worker_2_loop](listing/064000.lst#L1658) | Round 0 | Wait on FFA0B6 then run the 2 tick job |
| `$065B06` | [worker_4_loop](listing/064000.lst#L1671) | Round 0 | Wait on FFA0BC then run the 4 tick job |
| `$065B5A` | [worker_8_loop](listing/064000.lst#L1692) | Round 0 | Wait on FFA0C2 then run the 8 tick job |
| `$065B76` | [worker_1_loop](listing/064000.lst#L1703) | Round 0 | Wait on FFA0B0 then run the 1 tick job |
| `$065B92` | [worker_80_loop](listing/064000.lst#L1714) | Round 0 | Wait on FFA0CE then run the 80 tick job |
| `$06602E` | [task_1_tick](listing/064000.lst#L1994) | Round 0 | Clear channel 7 flag and enter the 1 tick loop |
| `$066202` | [task_event_99b4](listing/064000.lst#L2127) | Round 0 | Clear channel 10 flag and enter the FF99B4 loop |
| `$0662A4` | [task_16_ticks](listing/064000.lst#L2178) | Round 0 | Entry wrapper for the 16 tick worker |
| `$0662BC` | [task_2_ticks](listing/064000.lst#L2194) | Round 0 | Entry wrapper for the 2 tick worker |
| `$0662C4` | [task_4_ticks](listing/064000.lst#L2199) | Round 0 | Entry wrapper for the 4 tick worker |
| `$0662CC` | [task_160_ticks](listing/064000.lst#L2204) | Round 0 | Entry wrapper for the 160 tick worker |
| `$0662FC` | [task_80_ticks](listing/064000.lst#L2229) | Round 0 | Entry wrapper for the 80 tick worker |
| `$066314` | [task_8_ticks](listing/064000.lst#L2242) | Round 0 | Entry wrapper for the 8 tick worker |
| `$066D58` | [periodic_task_setup](listing/064000.lst#L2948) | Round 0 | Install seven periodic task frames and timer events |
| `$066ED8` | [event_task_setup](listing/064000.lst#L3040) | Round 0 | Install the event task before returning from initialization |

## VPW

| Address | Name | Evidence | Role |
|---|---|---|---|
| `$0005DE` | boot_class3 | Interface | Boot status class 3 path |
| `$001396` | [boot_irq_vpw](listing/000000.lst#L76) | Static | Boot level 1 autovector |
| `$00147C` | [boot_receive](listing/000000.lst#L157) | Static | Consume status and data into a boot receive record |
| `$001556` | boot_stream | Interface | Boot pending output service |
| `$001992` | boot_record_consumer | Interface | Boot receive record consumer |
| `$00208E` | [boot_status](listing/000000.lst#L341) | Static | Read a status byte with the interrupt mask raised |
| `$0399D2` | [consume_records](listing/038000.lst#L1890) | Static | Process length prefixed messages on the application queue |
| `$039ED0` | [rx_advance](listing/038000.lst#L2043) | Static | Advance reader by length plus one and test for wrap |
| `$049BC0` | [vpw_irq_callback](listing/048000.lst#L1454) | Static | Port callback reached through application slot 25 |
| `$051F84` | [drain_events](listing/050000.lst#L1538) | Static | Read port events and publish complete receive records |
| `$056BA2` | [irq_vpw](listing/054000.lst#L1403) | Static | Slot 25 loads the VPW callback |
| `$058114` | [schedule_tx](listing/058000.lst#L18) | Round 3 | Choose pending message output |
| `$058BEE` | [read_event](listing/058000.lst#L590) | Static | Convert port status and word into an event |
| `$058F50` | [call_message_service](listing/058000.lst#L794) | Round 3 | Periodic call into the three part message service |
| `$05CF5C` | [message_init](listing/05C000.lst#L947) | Round 0 | Set up the application port and receive queue |
| `$05CFAC` | [rx_ring_init](listing/05C000.lst#L967) | Round 0 | Clear thirty words and initialize the three cursors |
| `$05DFE4` | stream_tx | Interface | Existing transmit stream interface |
| `$05E078` | [build_message](listing/05C000.lst#L1769) | Round 7 | Stage a header and call the payload formatter |
| `$05F654` | [status_flags](listing/05C000.lst#L2846) | Round 15 | Map port status into software flags |
| `$061510` | [stage_byte](listing/060000.lst#L953) | Round 7 | Transmit the preceding byte and hold D0.B |
| `$0639AA` | [port_control_1803](listing/060000.lst#L3100) | Static | Issue the 1803 control word |
| `$063C1E` | [port_control_0300](listing/060000.lst#L3213) | Static | Issue the 0300 control word |
| `$0649D2` | [port_init](listing/064000.lst#L639) | Round 0 | Clear transmit state and issue the 1802 control word |
| `$064D92` | [finish_tx](listing/064000.lst#L870) | Round 7 | Send the held final byte with control 0C and clear phase |
| `$064E8E` | [port_control_2000](listing/064000.lst#L940) | Static | Issue the 2000 control word |
| `$065110` | [clear_tx](listing/064000.lst#L1103) | Static | Clear the transmit phase and issue the E000 control word |
| `$0654F8` | [port_control_4000](listing/064000.lst#L1333) | Static | Issue the 4000 control word |
| `$065EBC` | [rx_worker](listing/064000.lst#L1882) | Round 0 | Wait on FFB300 then call the message consumer |
| `$065FA2` | [message_service](listing/064000.lst#L1947) | Round 3 | Three calls with the transmit scheduler in the middle |
| `$0660A0` | [post_rx](listing/064000.lst#L2025) | Static | Post a receive notification to the waiting worker |
