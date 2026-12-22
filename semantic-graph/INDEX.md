# BMHM semantic module index

Open an ID for its JSON definition or a name for the reviewed pseudo-C. Read and write counts refer to instruction sites. A read-modify-write contributes to both. An asterisk marks an alternate-only module.

[Guide](README.md) · [Legacy symbols](indexes/legacy.json) · [Control edges](indexes/edges.json) · [Instruction owners](indexes/owners.json)

[Drivers (9)](#drivers) · [Emissions (12)](#emissions) · [Fuel (69)](#fuel) · [Idle (31)](#idle) · [Interrupts (13)](#interrupts) · [Kernel (2)](#kernel) · [Math (9)](#math) · [Sensors (18)](#sensors) · [Serial (15)](#serial) · [Service (64)](#service) · [Slots (18)](#slots) · [Spark (33)](#spark) · [Startup (9)](#startup) · [System (13)](#system) · [Transmission (73)](#transmission)

## Drivers

| ID | Semantic module | Bytes | Reads | Writes | Legacy symbols |
|---|---|---:|---:|---:|---|
| [7594](nodes/drivers/7594.json) | [reference crank timer](../Semantically%20structured%20pseudo-source/modules/drivers/7594_reference_crank_timer.pseudo.c) | 150 | 23 | 16 | `pcm_reference_crank_timer` |
| [77C7](nodes/drivers/77C7.json) | [reference compare arm](../Semantically%20structured%20pseudo-source/modules/drivers/77C7_reference_compare_arm.pseudo.c) | 96 | 16 | 10 | `pcm_reference_timer_arm` |
| [CC7C](nodes/drivers/CC7C.json) | [register refresh](../Semantically%20structured%20pseudo-source/modules/drivers/CC7C_register_refresh.pseudo.c) | 69 | 0 | 20 | `pcm_refresh_registers` |
| [F25F](nodes/drivers/F25F.json) | [adc convert](../Semantically%20structured%20pseudo-source/modules/drivers/F25F_adc_convert.pseudo.c) | 22 | 4 | 4 | `pcm_adc_convert` |
| [F275](nodes/drivers/F275.json) | [adc mux](../Semantically%20structured%20pseudo-source/modules/drivers/F275_adc_mux.pseudo.c) | 11 | 2 | 2 | `pcm_adc_mux` |
| [F3E4](nodes/drivers/F3E4.json) | [board bit toggle](../Semantically%20structured%20pseudo-source/modules/drivers/F3E4_board_bit_toggle.pseudo.c) | 9 | 1 | 1 | `pcm_heartbeat_toggle` |
| [F3ED](nodes/drivers/F3ED.json) | [delay return](../Semantically%20structured%20pseudo-source/modules/drivers/F3ED_delay_return.pseudo.c) | 1 | 0 | 0 | — |
| [F3EE](nodes/drivers/F3EE.json) | [board latch](../Semantically%20structured%20pseudo-source/modules/drivers/F3EE_board_latch.pseudo.c) | 18 | 2 | 1 | `pcm_board_latch` |
| [F400](nodes/drivers/F400.json) | [board ports](../Semantically%20structured%20pseudo-source/modules/drivers/F400_board_ports.pseudo.c) | 32 | 5 | 5 | `pcm_board_ports` |

## Emissions

| ID | Semantic module | Bytes | Reads | Writes | Legacy symbols |
|---|---|---:|---:|---:|---|
| [CCC1](nodes/emissions/CCC1.json) | [air shared outputs](../Semantically%20structured%20pseudo-source/modules/emissions/CCC1_air_shared_outputs.pseudo.c) | 109 | 21 | 4 | `pcm_air_shared_outputs` |
| [CD2E](nodes/emissions/CD2E.json) | [air purge publication](../Semantically%20structured%20pseudo-source/modules/emissions/CD2E_air_purge_publication.pseudo.c) | 98 | 18 | 13 | — |
| [CD90](nodes/emissions/CD90.json) | [shared and lamp publication](../Semantically%20structured%20pseudo-source/modules/emissions/CD90_shared_and_lamp_publication.pseudo.c) | 82 | 10 | 2 | — |
| [CDE2](nodes/emissions/CDE2.json) | [tcc nonelectronic output](../Semantically%20structured%20pseudo-source/modules/emissions/CDE2_tcc_nonelectronic_output.pseudo.c) | 21 | 2 | 1 | — |
| [CDF7](nodes/emissions/CDF7.json) | [egr output](../Semantically%20structured%20pseudo-source/modules/emissions/CDF7_egr_output.pseudo.c) | 25 | 4 | 1 | `pcm_egr_output` |
| [CF16](nodes/emissions/CF16.json) | [egr demand](../Semantically%20structured%20pseudo-source/modules/emissions/CF16_egr_demand.pseudo.c) | 296 | 63 | 10 | `pcm_egr_demand` |
| [D03E](nodes/emissions/D03E.json) | [egr flow](../Semantically%20structured%20pseudo-source/modules/emissions/D03E_egr_flow.pseudo.c) | 272 | 33 | 7 | `pcm_egr_flow` |
| [D14E](nodes/emissions/D14E.json) | [egr feedback](../Semantically%20structured%20pseudo-source/modules/emissions/D14E_egr_feedback.pseudo.c) | 168 | 24 | 14 | `pcm_egr_feedback` |
| [D1F6](nodes/emissions/D1F6.json) | [egr control](../Semantically%20structured%20pseudo-source/modules/emissions/D1F6_egr_control.pseudo.c) | 188 | 26 | 11 | `pcm_egr_control` |
| [D2B2](nodes/emissions/D2B2.json) | [canister purge](../Semantically%20structured%20pseudo-source/modules/emissions/D2B2_canister_purge.pseudo.c) | 254 | 42 | 12 | `pcm_canister_purge` |
| [D3B0](nodes/emissions/D3B0.json) | [catalyst estimate](../Semantically%20structured%20pseudo-source/modules/emissions/D3B0_catalyst_estimate.pseudo.c) | 194 | 28 | 11 | `pcm_catalyst_estimate` |
| [D472](nodes/emissions/D472.json) | [manifold tuning](../Semantically%20structured%20pseudo-source/modules/emissions/D472_manifold_tuning.pseudo.c) | 49 | 11 | 2 | `pcm_manifold_tuning` |

## Fuel

| ID | Semantic module | Bytes | Reads | Writes | Legacy symbols |
|---|---|---:|---:|---:|---|
| [7535](nodes/fuel/7535.json) | [reference crank](../Semantically%20structured%20pseudo-source/modules/fuel/7535_reference_crank.pseudo.c) | 133 | 16 | 8 | `pcm_reference_crank` |
| [7650](nodes/fuel/7650.json) | [reference decay](../Semantically%20structured%20pseudo-source/modules/fuel/7650_reference_decay.pseudo.c) | 70 | 10 | 4 | `pcm_reference_decay` |
| [7696](nodes/fuel/7696.json) | [reference run](../Semantically%20structured%20pseudo-source/modules/fuel/7696_reference_run.pseudo.c) | 207 | 29 | 18 | `pcm_reference_run` |
| [7765](nodes/fuel/7765.json) | [reference common return](../Semantically%20structured%20pseudo-source/modules/fuel/7765_reference_common_return.pseudo.c) | 98 | 19 | 5 | `pcm_reference_common` |
| [7827](nodes/fuel/7827.json) | [crank event gain](../Semantically%20structured%20pseudo-source/modules/fuel/7827_crank_event_gain.pseudo.c) | 51 | 5 | 0 | `pcm_crank_event_gain` |
| [785A](nodes/fuel/785A.json) | [reference bank guard](../Semantically%20structured%20pseudo-source/modules/fuel/785A_reference_bank_guard.pseudo.c) | 27 | 4 | 2 | `pcm_reference_bank_guard` |
| [7D4B](nodes/fuel/7D4B.json) | [fuel ignition entry](../Semantically%20structured%20pseudo-source/modules/fuel/7D4B_fuel_ignition_entry.pseudo.c) | 107 | 17 | 24 | `pcm_fuel_control`, `pcm_fuel_cycle`, `pcm_fuel_ignition`, `pcm_fuel_ignition_precheck`, `pcm_fuel_input_prefix`, `pcm_fuel_ram_owner_read16`, `pcm_fuel_ram_owner_read8`, `pcm_fuel_ram_owner_write16`, `pcm_fuel_ram_owner_write8` |
| [7DF1](nodes/fuel/7DF1.json) | [fuel input prefix](../Semantically%20structured%20pseudo-source/modules/fuel/7DF1_fuel_input_prefix.pseudo.c) | 94 | 14 | 5 | `pcm_fuel_density`, `pcm_fuel_input_precalculate`, `pcm_fuel_inputs`, `pcm_fuel_oxygen_filter`, `pcm_fuel_throttle` |
| [7E4F](nodes/fuel/7E4F.json) | [crank run admission](../Semantically%20structured%20pseudo-source/modules/fuel/7E4F_crank_run_admission.pseudo.c) | 99 | 9 | 5 | `pcm_fuel_admit`, `pcm_fuel_crank_prepare` |
| [7EB2](nodes/fuel/7EB2.json) | [map acceleration](../Semantically%20structured%20pseudo-source/modules/fuel/7EB2_map_acceleration.pseudo.c) | 111 | 14 | 5 | `pcm_fuel_acceleration`, `pcm_fuel_map_acceleration` |
| [7F21](nodes/fuel/7F21.json) | [tps acceleration](../Semantically%20structured%20pseudo-source/modules/fuel/7F21_tps_acceleration.pseudo.c) | 101 | 15 | 4 | `pcm_fuel_tps_acceleration` |
| [7F86](nodes/fuel/7F86.json) | [ve selection](../Semantically%20structured%20pseudo-source/modules/fuel/7F86_ve_selection.pseudo.c) | 82 | 14 | 4 | `pcm_fuel_ve` |
| [7FD8](nodes/fuel/7FD8.json) | [base pulse](../Semantically%20structured%20pseudo-source/modules/fuel/7FD8_base_pulse.pseudo.c) | 90 | 10 | 4 | `pcm_fuel_air_charge`, `pcm_fuel_base`, `pcm_fuel_base_publish` |
| [8032](nodes/fuel/8032.json) | [egr blm](../Semantically%20structured%20pseudo-source/modules/fuel/8032_egr_blm.pseudo.c) | 38 | 5 | 2 | `pcm_fuel_egr_blm` |
| [8058](nodes/fuel/8058.json) | [cut gate and scale](../Semantically%20structured%20pseudo-source/modules/fuel/8058_cut_gate_and_scale.pseudo.c) | 180 | 31 | 10 | `pcm_fuel_blm_scale`, `pcm_fuel_cut_gate`, `pcm_fuel_pulse_scale` |
| [810C](nodes/fuel/810C.json) | [acceleration reservoir](../Semantically%20structured%20pseudo-source/modules/fuel/810C_acceleration_reservoir.pseudo.c) | 105 | 22 | 12 | `pcm_fuel_acceleration_reservoir` |
| [8175](nodes/fuel/8175.json) | [decel gate reduction](../Semantically%20structured%20pseudo-source/modules/fuel/8175_decel_gate_reduction.pseudo.c) | 216 | 43 | 10 | `pcm_fuel_decel_gate`, `pcm_fuel_reduction` |
| [824D](nodes/fuel/824D.json) | [enleanment](../Semantically%20structured%20pseudo-source/modules/fuel/824D_enleanment.pseudo.c) | 160 | 19 | 8 | `pcm_fuel_cut_decel`, `pcm_fuel_enleanment` |
| [82ED](nodes/fuel/82ED.json) | [post corrections](../Semantically%20structured%20pseudo-source/modules/fuel/82ED_post_corrections.pseudo.c) | 196 | 22 | 8 | `pcm_fuel_baro_battery`, `pcm_fuel_construct`, `pcm_fuel_derivative_correction`, `pcm_fuel_feedback_apply`, `pcm_fuel_post_corrections` |
| [83B1](nodes/fuel/83B1.json) | [delivery route](../Semantically%20structured%20pseudo-source/modules/fuel/83B1_delivery_route.pseudo.c) | 197 | 28 | 13 | `pcm_fuel_async_accumulate`, `pcm_fuel_cpi_prepare`, `pcm_fuel_route` |
| [8476](nodes/fuel/8476.json) | [async packet](../Semantically%20structured%20pseudo-source/modules/fuel/8476_async_packet.pseudo.c) | 70 | 12 | 8 | `pcm_fuel_packet`, `pcm_fuel_packet_emit`, `pcm_fuel_packet_select` |
| [84BC](nodes/fuel/84BC.json) | [synchronous finalizer](../Semantically%20structured%20pseudo-source/modules/fuel/84BC_synchronous_finalizer.pseudo.c) | 57 | 9 | 4 | `pcm_fuel_calculate`, `pcm_fuel_deliver`, `pcm_fuel_finalize`, `pcm_fuel_running` |
| [84F5](nodes/fuel/84F5.json) | [fuel publication](../Semantically%20structured%20pseudo-source/modules/fuel/84F5_fuel_publication.pseudo.c) | 55 | 3 | 4 | `pcm_fuel_publish` |
| [852C](nodes/fuel/852C.json) | [fuel scheduled tail](../Semantically%20structured%20pseudo-source/modules/fuel/852C_fuel_scheduled_tail.pseudo.c) | 28 | 2 | 0 | `pcm_fuel_schedule`, `pcm_fuel_scheduled_tail` |
| [8548](nodes/fuel/8548.json) | [fuel async](../Semantically%20structured%20pseudo-source/modules/fuel/8548_fuel_async.pseudo.c) | 67 | 4 | 3 | `pcm_fuel_async` |
| [858B](nodes/fuel/858B.json) | [crank coordinate pulse](../Semantically%20structured%20pseudo-source/modules/fuel/858B_crank_coordinate_pulse.pseudo.c) | 136 | 8 | 0 | `pcm_fuel_crank_coordinate`, `pcm_fuel_crank_pulse` |
| [8613](nodes/fuel/8613.json) | [fuel battery state](../Semantically%20structured%20pseudo-source/modules/fuel/8613_fuel_battery_state.pseudo.c) | 42 | 8 | 5 | `pcm_fuel_battery_state` |
| [863D](nodes/fuel/863D.json) | [oxygen activity](../Semantically%20structured%20pseudo-source/modules/fuel/863D_oxygen_activity.pseudo.c) | 37 | 7 | 2 | `pcm_oxygen_activity`, `pcm_oxygen_control` |
| [8662](nodes/fuel/8662.json) | [oxygen thresholds](../Semantically%20structured%20pseudo-source/modules/fuel/8662_oxygen_thresholds.pseudo.c) | 78 | 8 | 5 | `pcm_oxygen_thresholds` |
| [86B0](nodes/fuel/86B0.json) | [oxygen direction](../Semantically%20structured%20pseudo-source/modules/fuel/86B0_oxygen_direction.pseudo.c) | 66 | 13 | 4 | `pcm_oxygen_direction` |
| [86F2](nodes/fuel/86F2.json) | [oxygen admission](../Semantically%20structured%20pseudo-source/modules/fuel/86F2_oxygen_admission.pseudo.c) | 158 | 30 | 8 | `pcm_oxygen_admit`, `pcm_oxygen_neutral` |
| [8790](nodes/fuel/8790.json) | [oxygen proportional](../Semantically%20structured%20pseudo-source/modules/fuel/8790_oxygen_proportional.pseudo.c) | 223 | 29 | 10 | `pcm_oxygen_proportional` |
| [886F](nodes/fuel/886F.json) | [oxygen integrator](../Semantically%20structured%20pseudo-source/modules/fuel/886F_oxygen_integrator.pseudo.c) | 94 | 14 | 3 | `pcm_oxygen_integrator` |
| [88CD](nodes/fuel/88CD.json) | [oxygen window](../Semantically%20structured%20pseudo-source/modules/fuel/88CD_oxygen_window.pseudo.c) | 28 | 3 | 2 | `pcm_oxygen_window` |
| [88E9](nodes/fuel/88E9.json) | [oxygen combine](../Semantically%20structured%20pseudo-source/modules/fuel/88E9_oxygen_combine.pseudo.c) | 53 | 9 | 2 | `pcm_oxygen_combine` |
| [891E](nodes/fuel/891E.json) | [afr base](../Semantically%20structured%20pseudo-source/modules/fuel/891E_afr_base.pseudo.c) | 125 | 17 | 7 | `pcm_fuel_afr`, `pcm_fuel_afr_base`, `pcm_fuel_afr_learning` |
| [899B](nodes/fuel/899B.json) | [afr idle](../Semantically%20structured%20pseudo-source/modules/fuel/899B_afr_idle.pseudo.c) | 135 | 30 | 8 | `pcm_fuel_afr_idle` |
| [8A22](nodes/fuel/8A22.json) | [afr bias](../Semantically%20structured%20pseudo-source/modules/fuel/8A22_afr_bias.pseudo.c) | 112 | 21 | 2 | `pcm_fuel_afr_bias` |
| [8A92](nodes/fuel/8A92.json) | [power enrichment](../Semantically%20structured%20pseudo-source/modules/fuel/8A92_power_enrichment.pseudo.c) | 422 | 76 | 20 | `pcm_fuel_pe` |
| [8C38](nodes/fuel/8C38.json) | [afr publish](../Semantically%20structured%20pseudo-source/modules/fuel/8C38_afr_publish.pseudo.c) | 59 | 9 | 4 | `pcm_fuel_afr_finish` |
| [8C73](nodes/fuel/8C73.json) | [blm selection](../Semantically%20structured%20pseudo-source/modules/fuel/8C73_blm_selection.pseudo.c) | 299 | 50 | 8 | `pcm_blm_control`, `pcm_blm_select` |
| [8D9E](nodes/fuel/8D9E.json) | [blm transition](../Semantically%20structured%20pseudo-source/modules/fuel/8D9E_blm_transition.pseudo.c) | 81 | 17 | 4 | `pcm_blm_transition` |
| [8DEF](nodes/fuel/8DEF.json) | [fuel decel history](../Semantically%20structured%20pseudo-source/modules/fuel/8DEF_fuel_decel_history.pseudo.c) | 46 | 9 | 4 | `pcm_fuel_decel_history` |
| [8E1D](nodes/fuel/8E1D.json) | [blm learning](../Semantically%20structured%20pseudo-source/modules/fuel/8E1D_blm_learning.pseudo.c) | 151 | 23 | 9 | `pcm_blm_learn` |
| [8EB4](nodes/fuel/8EB4.json) | [governor admission](../Semantically%20structured%20pseudo-source/modules/fuel/8EB4_governor_admission.pseudo.c) | 21 | 3 | 1 | `pcm_fuel_governor_target`, `pcm_governor_target` |
| [8EC9](nodes/fuel/8EC9.json) | [governor rpm and hook](../Semantically%20structured%20pseudo-source/modules/fuel/8EC9_governor_rpm_and_hook.pseudo.c) | 27 | 5 | 3 | `pcm_fuel_governor_error` |
| [8EE4](nodes/fuel/8EE4.json) | [governor vss gate](../Semantically%20structured%20pseudo-source/modules/fuel/8EE4_governor_vss_gate.pseudo.c) | 87 | 14 | 8 | `pcm_fuel_governor_vss_gate` |
| [8F3B](nodes/fuel/8F3B.json) | [governor mode](../Semantically%20structured%20pseudo-source/modules/fuel/8F3B_governor_mode.pseudo.c) | 36 | 7 | 3 | `pcm_fuel_governor_tps_mode` |
| [8F5F](nodes/fuel/8F5F.json) | [governor rate](../Semantically%20structured%20pseudo-source/modules/fuel/8F5F_governor_rate.pseudo.c) | 109 | 11 | 6 | `pcm_fuel_governor_compute`, `pcm_fuel_governor_rate` |
| [8FCC](nodes/fuel/8FCC.json) | [governor active target](../Semantically%20structured%20pseudo-source/modules/fuel/8FCC_governor_active_target.pseudo.c) | 68 | 11 | 2 | `pcm_fuel_governor_ordinary` |
| [9010](nodes/fuel/9010.json) | [governor anticipation](../Semantically%20structured%20pseudo-source/modules/fuel/9010_governor_anticipation.pseudo.c) | 135 | 22 | 4 | `pcm_fuel_governor_lead` |
| [9097](nodes/fuel/9097.json) | [governor publish](../Semantically%20structured%20pseudo-source/modules/fuel/9097_governor_publish.pseudo.c) | 60 | 11 | 2 | `pcm_fuel_governor_finish` |
| [90D3](nodes/fuel/90D3.json) | [governor actuator](../Semantically%20structured%20pseudo-source/modules/fuel/90D3_governor_actuator.pseudo.c) | 148 | 18 | 7 | `pcm_fuel_governor_drive`, `pcm_governor_actuator` |
| [AE5C](nodes/fuel/AE5C.json) | [fuel authorization](../Semantically%20structured%20pseudo-source/modules/fuel/AE5C_fuel_authorization.pseudo.c) | 41 | 7 | 2 | `pcm_fuel_authorize` |
| [E286](nodes/fuel/E286.json) | [pump feedback](../Semantically%20structured%20pseudo-source/modules/fuel/E286_pump_feedback.pseudo.c) | 66 | 15 | 5 | `pcm_fuel_slow`, `pcm_pump_feedback` |
| [E2C8](nodes/fuel/E2C8.json) | [charge temperature](../Semantically%20structured%20pseudo-source/modules/fuel/E2C8_charge_temperature.pseudo.c) | 51 | 6 | 1 | `pcm_fuel_charge_temperature` |
| [E2FB](nodes/fuel/E2FB.json) | [injector offset](../Semantically%20structured%20pseudo-source/modules/fuel/E2FB_injector_offset.pseudo.c) | 11 | 1 | 1 | `pcm_injector_offset` |
| [E306](nodes/fuel/E306.json) | [slow fuel phase](../Semantically%20structured%20pseudo-source/modules/fuel/E306_slow_fuel_phase.pseudo.c) | 5 | 1 | 0 | — |
| [E30B](nodes/fuel/E30B.json) | [fuel transient gains](../Semantically%20structured%20pseudo-source/modules/fuel/E30B_fuel_transient_gains.pseudo.c) | 49 | 4 | 3 | `pcm_fuel_transient_gains` |
| [E33C](nodes/fuel/E33C.json) | [fuel startup seed](../Semantically%20structured%20pseudo-source/modules/fuel/E33C_fuel_startup_seed.pseudo.c) | 83 | 9 | 7 | `pcm_fuel_startup`, `pcm_fuel_startup_seed` |
| [E38F](nodes/fuel/E38F.json) | [fuel startup context](../Semantically%20structured%20pseudo-source/modules/fuel/E38F_fuel_startup_context.pseudo.c) | 44 | 8 | 2 | `pcm_fuel_startup_context` |
| [E3BB](nodes/fuel/E3BB.json) | [fuel startup afr decay](../Semantically%20structured%20pseudo-source/modules/fuel/E3BB_fuel_startup_afr_decay.pseudo.c) | 129 | 21 | 8 | `pcm_fuel_startup_afr` |
| [E43C](nodes/fuel/E43C.json) | [fuel startup spark decay](../Semantically%20structured%20pseudo-source/modules/fuel/E43C_fuel_startup_spark_decay.pseudo.c) | 59 | 9 | 4 | `pcm_fuel_startup_spark` |
| [E477](nodes/fuel/E477.json) | [closed loop fault gate](../Semantically%20structured%20pseudo-source/modules/fuel/E477_closed_loop_fault_gate.pseudo.c) | 28 | 5 | 1 | `pcm_closed_loop_admit` |
| [E493](nodes/fuel/E493.json) | [closed loop activity warmup](../Semantically%20structured%20pseudo-source/modules/fuel/E493_closed_loop_activity_warmup.pseudo.c) | 87 | 18 | 4 | — |
| [E4EA](nodes/fuel/E4EA.json) | [closed loop mode](../Semantically%20structured%20pseudo-source/modules/fuel/E4EA_closed_loop_mode.pseudo.c) | 52 | 13 | 6 | — |
| [E51E](nodes/fuel/E51E.json) | [blm learning admission](../Semantically%20structured%20pseudo-source/modules/fuel/E51E_blm_learning_admission.pseudo.c) | 68 | 16 | 2 | — |
| [F280](nodes/fuel/F280.json) | [blm reset](../Semantically%20structured%20pseudo-source/modules/fuel/F280_blm_reset.pseudo.c) | 14 | 0 | 1 | `pcm_blm_reset` |
| [F28E](nodes/fuel/F28E.json) | [blm boot clamp](../Semantically%20structured%20pseudo-source/modules/fuel/F28E_blm_boot_clamp.pseudo.c) | 28 | 4 | 2 | `pcm_blm_boot_clamp` |

## Idle

| ID | Semantic module | Bytes | Reads | Writes | Legacy symbols |
|---|---|---:|---:|---:|---|
| [91A3](nodes/idle/91A3.json) | [iac step](../Semantically%20structured%20pseudo-source/modules/idle/91A3_iac_step.pseudo.c) | 107 | 15 | 5 | `pcm_iac_step` |
| [920E](nodes/idle/920E.json) | [kicker disable](../Semantically%20structured%20pseudo-source/modules/idle/920E_kicker_disable.pseudo.c) | 24 | 6 | 5 | `pcm_iac_kicker_disable` |
| [9226](nodes/idle/9226.json) | [iac kicker enable](../Semantically%20structured%20pseudo-source/modules/idle/9226_iac_kicker_enable.pseudo.c) | 26 | 6 | 4 | `pcm_iac_kicker_enable` |
| [9240](nodes/idle/9240.json) | [ring request](../Semantically%20structured%20pseudo-source/modules/idle/9240_ring_request.pseudo.c) | 7 | 1 | 1 | — |
| [9247](nodes/idle/9247.json) | [iac switch carry](../Semantically%20structured%20pseudo-source/modules/idle/9247_iac_switch_carry.pseudo.c) | 9 | 1 | 0 | — |
| [9250](nodes/idle/9250.json) | [iac switch sample](../Semantically%20structured%20pseudo-source/modules/idle/9250_iac_switch_sample.pseudo.c) | 14 | 1 | 0 | — |
| [925E](nodes/idle/925E.json) | [iac boot](../Semantically%20structured%20pseudo-source/modules/idle/925E_iac_boot.pseudo.c) | 70 | 11 | 4 | `pcm_iac_boot` |
| [92A4](nodes/idle/92A4.json) | [seed integral cells](../Semantically%20structured%20pseudo-source/modules/idle/92A4_seed_integral_cells.pseudo.c) | 77 | 9 | 9 | `pcm_iac_seed_cells` |
| [92F1](nodes/idle/92F1.json) | [restore learned cells](../Semantically%20structured%20pseudo-source/modules/idle/92F1_restore_learned_cells.pseudo.c) | 212 | 34 | 16 | `pcm_iac_restore` |
| [93C5](nodes/idle/93C5.json) | [step disable](../Semantically%20structured%20pseudo-source/modules/idle/93C5_step_disable.pseudo.c) | 11 | 2 | 1 | `pcm_iac_step_disable` |
| [93D0](nodes/idle/93D0.json) | [iac control](../Semantically%20structured%20pseudo-source/modules/idle/93D0_iac_control.pseudo.c) | 65 | 11 | 4 | `pcm_iac_control` |
| [9411](nodes/idle/9411.json) | [iac start](../Semantically%20structured%20pseudo-source/modules/idle/9411_iac_start.pseudo.c) | 294 | 33 | 32 | `pcm_iac_start` |
| [9537](nodes/idle/9537.json) | [iac context](../Semantically%20structured%20pseudo-source/modules/idle/9537_iac_context.pseudo.c) | 359 | 68 | 19 | `pcm_iac_context` |
| [969E](nodes/idle/969E.json) | [iac error](../Semantically%20structured%20pseudo-source/modules/idle/969E_iac_error.pseudo.c) | 171 | 29 | 15 | `pcm_iac_error` |
| [9749](nodes/idle/9749.json) | [iac correction sequence](../Semantically%20structured%20pseudo-source/modules/idle/9749_iac_correction_sequence.pseudo.c) | 9 | 0 | 0 | — |
| [9752](nodes/idle/9752.json) | [iac compose](../Semantically%20structured%20pseudo-source/modules/idle/9752_iac_compose.pseudo.c) | 235 | 34 | 6 | `pcm_iac_compose` |
| [983D](nodes/idle/983D.json) | [iac convert](../Semantically%20structured%20pseudo-source/modules/idle/983D_iac_convert.pseudo.c) | 95 | 9 | 4 | `pcm_iac_convert` |
| [989C](nodes/idle/989C.json) | [iac desired](../Semantically%20structured%20pseudo-source/modules/idle/989C_iac_desired.pseudo.c) | 297 | 51 | 7 | `pcm_iac_desired` |
| [99C5](nodes/idle/99C5.json) | [iac integral](../Semantically%20structured%20pseudo-source/modules/idle/99C5_iac_integral.pseudo.c) | 603 | 105 | 27 | `pcm_iac_integral` |
| [9C20](nodes/idle/9C20.json) | [iac proportional](../Semantically%20structured%20pseudo-source/modules/idle/9C20_iac_proportional.pseudo.c) | 118 | 16 | 3 | `pcm_iac_proportional` |
| [9CA6](nodes/idle/9CA6.json) | [iac derivative](../Semantically%20structured%20pseudo-source/modules/idle/9CA6_iac_derivative.pseudo.c) | 87 | 10 | 4 | `pcm_iac_derivative` |
| [9CFD](nodes/idle/9CFD.json) | [iac follower](../Semantically%20structured%20pseudo-source/modules/idle/9CFD_iac_follower.pseudo.c) | 412 | 54 | 11 | `pcm_iac_follower` |
| [9E99](nodes/idle/9E99.json) | [iac background](../Semantically%20structured%20pseudo-source/modules/idle/9E99_iac_background.pseudo.c) | 10 | 1 | 0 | `pcm_iac_background` |
| [9EA3](nodes/idle/9EA3.json) | [iac movement](../Semantically%20structured%20pseudo-source/modules/idle/9EA3_iac_movement.pseudo.c) | 71 | 12 | 7 | `pcm_iac_movement` |
| [9EEA](nodes/idle/9EEA.json) | [iac kicker](../Semantically%20structured%20pseudo-source/modules/idle/9EEA_iac_kicker.pseudo.c) | 244 | 48 | 8 | `pcm_iac_kicker` |
| [9FDE](nodes/idle/9FDE.json) | [iac cold](../Semantically%20structured%20pseudo-source/modules/idle/9FDE_iac_cold.pseudo.c) | 335 | 52 | 16 | `pcm_iac_cold` |
| [A12D](nodes/idle/A12D.json) | [iac transition decay](../Semantically%20structured%20pseudo-source/modules/idle/A12D_iac_transition_decay.pseudo.c) | 39 | 7 | 3 | `pcm_iac_transition_decay` |
| [A154](nodes/idle/A154.json) | [iac transfer](../Semantically%20structured%20pseudo-source/modules/idle/A154_iac_transfer.pseudo.c) | 308 | 53 | 22 | `pcm_iac_transfer` |
| [A288](nodes/idle/A288.json) | [iac publish](../Semantically%20structured%20pseudo-source/modules/idle/A288_iac_publish.pseudo.c) | 40 | 6 | 3 | `pcm_iac_publish` |
| [A2B0](nodes/idle/A2B0.json) | [iac slow](../Semantically%20structured%20pseudo-source/modules/idle/A2B0_iac_slow.pseudo.c) | 343 | 62 | 25 | `pcm_iac_drive_limit`, `pcm_iac_kicker_diagnostic`, `pcm_iac_learning_diagnostic`, `pcm_iac_reset_admit`, `pcm_iac_reset_request`, `pcm_iac_slow`, `pcm_iac_slow_decays` |
| [A407](nodes/idle/A407.json) | [iac service](../Semantically%20structured%20pseudo-source/modules/idle/A407_iac_service.pseudo.c) | 95 | 13 | 5 | `pcm_iac_service` |

## Interrupts

| ID | Semantic module | Bytes | Reads | Writes | Legacy symbols |
|---|---|---:|---:|---:|---|
| [74EA](nodes/interrupts/74EA.json) | [reference prefix](../Semantically%20structured%20pseudo-source/modules/interrupts/74EA_reference_prefix.pseudo.c) | 49 | 8 | 5 | `pcm_reference_irq`, `pcm_reference_prefix` |
| [751B](nodes/interrupts/751B.json) | [reference adc dispatch](../Semantically%20structured%20pseudo-source/modules/interrupts/751B_reference_adc_dispatch.pseudo.c) | 26 | 3 | 2 | `pcm_reference_event` |
| [7875](nodes/interrupts/7875.json) | [oc5 output timer](../Semantically%20structured%20pseudo-source/modules/interrupts/7875_oc5_output_timer.pseudo.c) | 100 | 17 | 9 | `pcm_toc5_irq` |
| [78D9](nodes/interrupts/78D9.json) | [oc4 output timer](../Semantically%20structured%20pseudo-source/modules/interrupts/78D9_oc4_output_timer.pseudo.c) | 100 | 17 | 9 | `pcm_toc4_irq` |
| [793D](nodes/interrupts/793D.json) | [toc3 irq admission](../Semantically%20structured%20pseudo-source/modules/interrupts/793D_toc3_irq_admission.pseudo.c) | 76 | 10 | 8 | `pcm_periodic_irq`, `pcm_periodic_irq_resume`, `pcm_timer_stack_guard` |
| [CE7C](nodes/interrupts/CE7C.json) | [oc1 knock observation](../Semantically%20structured%20pseudo-source/modules/interrupts/CE7C_oc1_knock_observation.pseudo.c) | 63 | 7 | 3 | `pcm_oc1_irq` |
| [F7EA](nodes/interrupts/F7EA.json) | [sci irq](../Semantically%20structured%20pseudo-source/modules/interrupts/F7EA_sci_irq.pseudo.c) | 56 | 8 | 3 | `pcm_sci_irq` |
| [FC04](nodes/interrupts/FC04.json) | [terminal traps](../Semantically%20structured%20pseudo-source/modules/interrupts/FC04_terminal_traps.pseudo.c) | 15 | 3 | 3 | `pcm_clock_failure`, `pcm_illegal_trap`, `pcm_swi_irq` |
| [FC09](nodes/interrupts/FC09.json) | [xirq frame edit](../Semantically%20structured%20pseudo-source/modules/interrupts/FC09_xirq_frame_edit.pseudo.c) | 8 | 1 | 1 | `pcm_xirq_irq` |
| [FC11](nodes/interrupts/FC11.json) | [factory reference ack](../Semantically%20structured%20pseudo-source/modules/interrupts/FC11_factory_reference_ack.pseudo.c) | 9 | 1 | 2 | `pcm_factory_reference_irq` |
| [FC1F](nodes/interrupts/FC1F.json) | [reset causes](../Semantically%20structured%20pseudo-source/modules/interrupts/FC1F_reset_causes.pseudo.c) | 11 | 2 | 2 | `pcm_cop_reset`, `pcm_external_reset` |
| [FC2F](nodes/interrupts/FC2F.json) | [timer fallback](../Semantically%20structured%20pseudo-source/modules/interrupts/FC2F_timer_fallback.pseudo.c) | 11 | 0 | 2 | `pcm_timer_fallback_irq` |
| [FC3A](nodes/interrupts/FC3A.json) | [overflow fallback](../Semantically%20structured%20pseudo-source/modules/interrupts/FC3A_overflow_fallback.pseudo.c) | 11 | 0 | 2 | `pcm_overflow_fallback_irq`, `pcm_spi_irq` |

## Kernel

| ID | Semantic module | Bytes | Reads | Writes | Legacy symbols |
|---|---|---:|---:|---:|---|
| [7989](nodes/kernel/7989.json) | [scheduler dispatch](../Semantically%20structured%20pseudo-source/modules/kernel/7989_scheduler_dispatch.pseudo.c) | 252 | 35 | 16 | `pcm_dispatch_fast`, `pcm_dispatch_slot`, `pcm_dispatcher`, `pcm_main_pass`, `pcm_phase_advance`, `pcm_profile_tail`, `pcm_watchdog_service` |
| [7B6D](nodes/kernel/7B6D.json) | [toc3 fast service](../Semantically%20structured%20pseudo-source/modules/kernel/7B6D_toc3_fast_service.pseudo.c) | 58 | 6 | 3 | `pcm_adc_feedback`, `pcm_fast_service` |

## Math

| ID | Semantic module | Bytes | Reads | Writes | Legacy symbols |
|---|---|---:|---:|---:|---|
| [F436](nodes/math/F436.json) | [word lag and shared entries](../Semantically%20structured%20pseudo-source/modules/math/F436_word_lag_and_shared_entries.pseudo.c) | 89 | 18 | 2 | `pcm_lag16`, `pcm_resident_lag_f420` |
| [F459](nodes/math/F459.json) | [byte target lag](../Semantically%20structured%20pseudo-source/modules/math/F459_byte_target_lag.pseudo.c) | 32 | 4 | 0 | `pcm_lag8` |
| [F499](nodes/math/F499.json) | [capped offset lookup](../Semantically%20structured%20pseudo-source/modules/math/F499_capped_offset_lookup.pseudo.c) | 11 | 2 | 0 | `pcm_lookup_capped` |
| [F4A4](nodes/math/F4A4.json) | [offset scaled lookup](../Semantically%20structured%20pseudo-source/modules/math/F4A4_offset_scaled_lookup.pseudo.c) | 25 | 4 | 0 | `pcm_lookup_offset`, `pcm_lookup_scaled` |
| [F4BD](nodes/math/F4BD.json) | [offset lookup16](../Semantically%20structured%20pseudo-source/modules/math/F4BD_offset_lookup16.pseudo.c) | 33 | 3 | 0 | `pcm_lookup16` |
| [F4DE](nodes/math/F4DE.json) | [two dimensional lookup](../Semantically%20structured%20pseudo-source/modules/math/F4DE_two_dimensional_lookup.pseudo.c) | 114 | 15 | 0 | `pcm_lookup2d` |
| [F550](nodes/math/F550.json) | [gain word](../Semantically%20structured%20pseudo-source/modules/math/F550_gain_word.pseudo.c) | 20 | 3 | 0 | `pcm_gain_word` |
| [F564](nodes/math/F564.json) \* | [rounded saturating multiply](../Semantically%20structured%20pseudo-source/modules/math/F564_rounded_saturating_multiply.pseudo.c) | 62 | 11 | 8 | — |
| [F5A2](nodes/math/F5A2.json) | [high word multiply](../Semantically%20structured%20pseudo-source/modules/math/F5A2_high_word_multiply.pseudo.c) | 45 | 10 | 5 | `pcm_resident_mul_f5a2` |

## Sensors

| ID | Semantic module | Bytes | Reads | Writes | Legacy symbols |
|---|---|---:|---:|---:|---|
| [7BA7](nodes/sensors/7BA7.json) | [common io](../Semantically%20structured%20pseudo-source/modules/sensors/7BA7_common_io.pseudo.c) | 108 | 16 | 5 | `pcm_common_io`, `pcm_map_input`, `pcm_vss_sample` |
| [7D21](nodes/sensors/7D21.json) | [brake filter](../Semantically%20structured%20pseudo-source/modules/sensors/7D21_brake_filter.pseudo.c) | 42 | 8 | 4 | `pcm_brake_filter` |
| [7DB6](nodes/sensors/7DB6.json) | [map transient](../Semantically%20structured%20pseudo-source/modules/sensors/7DB6_map_transient.pseudo.c) | 59 | 11 | 2 | `pcm_map_transient` |
| [9167](nodes/sensors/9167.json) | [input housekeeping](../Semantically%20structured%20pseudo-source/modules/sensors/9167_input_housekeeping.pseudo.c) | 60 | 11 | 7 | `pcm_input_housekeeping` |
| [B1AC](nodes/sensors/B1AC.json) | [throttle zero upward](../Semantically%20structured%20pseudo-source/modules/sensors/B1AC_throttle_zero_upward.pseudo.c) | 35 | 5 | 2 | `pcm_throttle_zero` |
| [B1CF](nodes/sensors/B1CF.json) | [throttle normalize](../Semantically%20structured%20pseudo-source/modules/sensors/B1CF_throttle_normalize.pseudo.c) | 33 | 3 | 1 | `pcm_throttle_normalize` |
| [C56F](nodes/sensors/C56F.json) | [battery acquisition](../Semantically%20structured%20pseudo-source/modules/sensors/C56F_battery_acquisition.pseudo.c) | 20 | 1 | 1 | `pcm_battery_input` |
| [C583](nodes/sensors/C583.json) | [baro input](../Semantically%20structured%20pseudo-source/modules/sensors/C583_baro_input.pseudo.c) | 145 | 22 | 2 | `pcm_baro_input` |
| [C614](nodes/sensors/C614.json) | [baro seed](../Semantically%20structured%20pseudo-source/modules/sensors/C614_baro_seed.pseudo.c) | 84 | 5 | 7 | `pcm_baro_seed` |
| [C96A](nodes/sensors/C96A.json) | [coolant conversion](../Semantically%20structured%20pseudo-source/modules/sensors/C96A_coolant_conversion.pseudo.c) | 86 | 14 | 7 | `pcm_coolant_input` |
| [C9C0](nodes/sensors/C9C0.json) | [coolant filter](../Semantically%20structured%20pseudo-source/modules/sensors/C9C0_coolant_filter.pseudo.c) | 55 | 11 | 3 | `pcm_coolant_filter` |
| [C9F7](nodes/sensors/C9F7.json) | [environment and burst gain](../Semantically%20structured%20pseudo-source/modules/sensors/C9F7_environment_and_burst_gain.pseudo.c) | 117 | 10 | 6 | `pcm_burst_gain`, `pcm_environment_inputs` |
| [CB15](nodes/sensors/CB15.json) | [ac switch inputs](../Semantically%20structured%20pseudo-source/modules/sensors/CB15_ac_switch_inputs.pseudo.c) | 288 | 56 | 22 | `pcm_ac_switch_inputs` |
| [CEDB](nodes/sensors/CEDB.json) | [knock sensor](../Semantically%20structured%20pseudo-source/modules/sensors/CEDB_knock_sensor.pseudo.c) | 59 | 9 | 4 | `pcm_knock_sensor` |
| [D4A3](nodes/sensors/D4A3.json) | [vss calculation filter](../Semantically%20structured%20pseudo-source/modules/sensors/D4A3_vss_calculation_filter.pseudo.c) | 72 | 8 | 6 | `pcm_vss_calculate`, `pcm_vss_filter` |
| [DBFB](nodes/sensors/DBFB.json) | [mat input](../Semantically%20structured%20pseudo-source/modules/sensors/DBFB_mat_input.pseudo.c) | 142 | 25 | 11 | `pcm_mat_input` |
| [F20D](nodes/sensors/F20D.json) | [auxiliary acquisition](../Semantically%20structured%20pseudo-source/modules/sensors/F20D_auxiliary_acquisition.pseudo.c) | 56 | 5 | 5 | `pcm_adc_auxiliary` |
| [F245](nodes/sensors/F245.json) | [primary acquisition](../Semantically%20structured%20pseudo-source/modules/sensors/F245_primary_acquisition.pseudo.c) | 26 | 4 | 3 | `pcm_adc_inputs` |

## Serial

| ID | Semantic module | Bytes | Reads | Writes | Legacy symbols |
|---|---|---:|---:|---:|---|
| [F5DC](nodes/serial/F5DC.json) | [connection probe](../Semantically%20structured%20pseudo-source/modules/serial/F5DC_connection_probe.pseudo.c) | 12 | 1 | 0 | `pcm_connection_probe` |
| [F5E8](nodes/serial/F5E8.json) | [serial poll](../Semantically%20structured%20pseudo-source/modules/serial/F5E8_serial_poll.pseudo.c) | 102 | 14 | 10 | `pcm_serial_poll` |
| [F781](nodes/serial/F781.json) | [serial idle](../Semantically%20structured%20pseudo-source/modules/serial/F781_serial_idle.pseudo.c) | 105 | 11 | 15 | `pcm_serial_idle` |
| [F822](nodes/serial/F822.json) | [serial transmit](../Semantically%20structured%20pseudo-source/modules/serial/F822_serial_transmit.pseudo.c) | 76 | 13 | 1 | `pcm_serial_transmit` |
| [F86E](nodes/serial/F86E.json) | [serial next](../Semantically%20structured%20pseudo-source/modules/serial/F86E_serial_next.pseudo.c) | 120 | 20 | 3 | `pcm_serial_memory_read16`, `pcm_serial_memory_read8`, `pcm_serial_next` |
| [F8E6](nodes/serial/F8E6.json) | [serial send](../Semantically%20structured%20pseudo-source/modules/serial/F8E6_serial_send.pseudo.c) | 14 | 2 | 3 | `pcm_serial_send` |
| [F8F4](nodes/serial/F8F4.json) | [serial finish](../Semantically%20structured%20pseudo-source/modules/serial/F8F4_serial_finish.pseudo.c) | 23 | 3 | 4 | `pcm_serial_finish` |
| [F90B](nodes/serial/F90B.json) | [serial receive](../Semantically%20structured%20pseudo-source/modules/serial/F90B_serial_receive.pseudo.c) | 28 | 5 | 2 | `pcm_serial_receive` |
| [F927](nodes/serial/F927.json) | [serial find](../Semantically%20structured%20pseudo-source/modules/serial/F927_serial_find.pseudo.c) | 20 | 3 | 0 | `pcm_serial_find` |
| [F93B](nodes/serial/F93B.json) | [serial header](../Semantically%20structured%20pseudo-source/modules/serial/F93B_serial_header.pseudo.c) | 48 | 3 | 5 | — |
| [F96B](nodes/serial/F96B.json) | [serial payload](../Semantically%20structured%20pseudo-source/modules/serial/F96B_serial_payload.pseudo.c) | 75 | 7 | 4 | `pcm_serial_memory_write8`, `pcm_serial_payload` |
| [F9B6](nodes/serial/F9B6.json) | [serial checksum](../Semantically%20structured%20pseudo-source/modules/serial/F9B6_serial_checksum.pseudo.c) | 8 | 1 | 0 | — |
| [F9BE](nodes/serial/F9BE.json) | [serial accept](../Semantically%20structured%20pseudo-source/modules/serial/F9BE_serial_accept.pseudo.c) | 106 | 12 | 7 | `pcm_serial_accept` |
| [FA28](nodes/serial/FA28.json) | [serial start](../Semantically%20structured%20pseudo-source/modules/serial/FA28_serial_start.pseudo.c) | 37 | 3 | 6 | `pcm_serial_driver`, `pcm_serial_start` |
| [FA4D](nodes/serial/FA4D.json) | [serial abort](../Semantically%20structured%20pseudo-source/modules/serial/FA4D_serial_abort.pseudo.c) | 14 | 0 | 3 | `pcm_serial_abort` |

## Service

| ID | Semantic module | Bytes | Reads | Writes | Legacy symbols |
|---|---|---:|---:|---:|---|
| [C4F5](nodes/service/C4F5.json) | [diagnostic slot f](../Semantically%20structured%20pseudo-source/modules/service/C4F5_diagnostic_slot_f.pseudo.c) | 31 | 0 | 0 | `pcm_diagnostic_slot_f` |
| [C8B1](nodes/service/C8B1.json) | [diagnostic slot 04](../Semantically%20structured%20pseudo-source/modules/service/C8B1_diagnostic_slot_04.pseudo.c) | 37 | 0 | 0 | `pcm_diagnostic_slot_04` |
| [DC89](nodes/service/DC89.json) | [diagnostic slot d](../Semantically%20structured%20pseudo-source/modules/service/DC89_diagnostic_slot_d.pseudo.c) | 183 | 31 | 27 | `pcm_diagnostic_slot_d` |
| [DD40](nodes/service/DD40.json) | [diagnostic engine inputs](../Semantically%20structured%20pseudo-source/modules/service/DD40_diagnostic_engine_inputs.pseudo.c) | 278 | 61 | 19 | `pcm_diagnostic_engine_inputs` |
| [DE56](nodes/service/DE56.json) | [diagnostic egr test](../Semantically%20structured%20pseudo-source/modules/service/DE56_diagnostic_egr_test.pseudo.c) | 372 | 68 | 27 | `pcm_diagnostic_egr_test` |
| [DFCA](nodes/service/DFCA.json) | [diagnostic engine feedback](../Semantically%20structured%20pseudo-source/modules/service/DFCA_diagnostic_engine_feedback.pseudo.c) | 336 | 69 | 22 | `pcm_diagnostic_engine_feedback` |
| [E11A](nodes/service/E11A.json) | [diagnostic report](../Semantically%20structured%20pseudo-source/modules/service/E11A_diagnostic_report.pseudo.c) | 210 | 32 | 16 | `pcm_diagnostic_report` |
| [E1EC](nodes/service/E1EC.json) | [diagnostic flash codes](../Semantically%20structured%20pseudo-source/modules/service/E1EC_diagnostic_flash_codes.pseudo.c) | 154 | 25 | 19 | `pcm_diagnostic_flash_codes` |
| [E5CF](nodes/service/E5CF.json) | [fault tps reaction](../Semantically%20structured%20pseudo-source/modules/service/E5CF_fault_tps_reaction.pseudo.c) | 34 | 8 | 2 | `pcm_resident_fault_e5cf` |
| [E5F1](nodes/service/E5F1.json) | [fault supply reaction](../Semantically%20structured%20pseudo-source/modules/service/E5F1_fault_supply_reaction.pseudo.c) | 26 | 6 | 2 | `pcm_resident_fault_e5f1` |
| [E60B](nodes/service/E60B.json) | [fault speed reaction](../Semantically%20structured%20pseudo-source/modules/service/E60B_fault_speed_reaction.pseudo.c) | 34 | 8 | 2 | `pcm_resident_fault_e60b` |
| [E62D](nodes/service/E62D.json) | [fault primary reaction](../Semantically%20structured%20pseudo-source/modules/service/E62D_fault_primary_reaction.pseudo.c) | 39 | 6 | 2 | `pcm_fault_primary_reaction` |
| [E654](nodes/service/E654.json) | [fault gate 654](../Semantically%20structured%20pseudo-source/modules/service/E654_fault_gate_654.pseudo.c) | 16 | 2 | 2 | `pcm_transmission_fault_gate_654` |
| [E664](nodes/service/E664.json) | [fault gate 664](../Semantically%20structured%20pseudo-source/modules/service/E664_fault_gate_664.pseudo.c) | 16 | 2 | 2 | `pcm_transmission_fault_gate_664` |
| [E674](nodes/service/E674.json) | [fault gate 674](../Semantically%20structured%20pseudo-source/modules/service/E674_fault_gate_674.pseudo.c) | 16 | 2 | 2 | `pcm_transmission_fault_gate_674` |
| [E684](nodes/service/E684.json) | [fault gate 684](../Semantically%20structured%20pseudo-source/modules/service/E684_fault_gate_684.pseudo.c) | 24 | 4 | 2 | `pcm_transmission_fault_gate_684` |
| [E69C](nodes/service/E69C.json) | [fault gate 69c](../Semantically%20structured%20pseudo-source/modules/service/E69C_fault_gate_69c.pseudo.c) | 16 | 2 | 2 | `pcm_transmission_fault_gate_69c` |
| [E6AC](nodes/service/E6AC.json) | [fault gate 6ac](../Semantically%20structured%20pseudo-source/modules/service/E6AC_fault_gate_6ac.pseudo.c) | 16 | 2 | 2 | `pcm_transmission_fault_gate_6ac` |
| [E6BC](nodes/service/E6BC.json) | [fault reaction mask](../Semantically%20structured%20pseudo-source/modules/service/E6BC_fault_reaction_mask.pseudo.c) | 40 | 4 | 0 | `pcm_fault_reaction_mask`, `pcm_transmission_mask_scan` |
| [E6E4](nodes/service/E6E4.json) | [fault reserved return](../Semantically%20structured%20pseudo-source/modules/service/E6E4_fault_reserved_return.pseudo.c) | 1 | 0 | 0 | — |
| [E6E5](nodes/service/E6E5.json) | [fault injection reaction](../Semantically%20structured%20pseudo-source/modules/service/E6E5_fault_injection_reaction.pseudo.c) | 16 | 2 | 2 | `pcm_fault_injection_reaction` |
| [E6F5](nodes/service/E6F5.json) | [fault range reaction](../Semantically%20structured%20pseudo-source/modules/service/E6F5_fault_range_reaction.pseudo.c) | 34 | 8 | 2 | `pcm_resident_fault_e6f5` |
| [E75F](nodes/service/E75F.json) | [diagnostic coolant adc low](../Semantically%20structured%20pseudo-source/modules/service/E75F_diagnostic_coolant_adc_low.pseudo.c) | 52 | 11 | 3 | `pcm_diagnostic_coolant_adc_low` |
| [E793](nodes/service/E793.json) | [diagnostic coolant adc high](../Semantically%20structured%20pseudo-source/modules/service/E793_diagnostic_coolant_adc_high.pseudo.c) | 52 | 11 | 3 | `pcm_diagnostic_coolant_adc_high` |
| [E7C7](nodes/service/E7C7.json) | [diagnostic tps high](../Semantically%20structured%20pseudo-source/modules/service/E7C7_diagnostic_tps_high.pseudo.c) | 65 | 14 | 5 | `pcm_resident_diag_e7c7` |
| [E808](nodes/service/E808.json) | [diagnostic tps low](../Semantically%20structured%20pseudo-source/modules/service/E808_diagnostic_tps_low.pseudo.c) | 63 | 14 | 5 | `pcm_resident_diag_e808` |
| [E847](nodes/service/E847.json) | [diagnostic vehicle speed](../Semantically%20structured%20pseudo-source/modules/service/E847_diagnostic_vehicle_speed.pseudo.c) | 129 | 29 | 5 | `pcm_resident_diag_e847` |
| [E8C8](nodes/service/E8C8.json) | [diagnostic range pattern](../Semantically%20structured%20pseudo-source/modules/service/E8C8_diagnostic_range_pattern.pseudo.c) | 61 | 13 | 5 | `pcm_resident_diag_e8c8` |
| [E905](nodes/service/E905.json) | [diagnostic brake set](../Semantically%20structured%20pseudo-source/modules/service/E905_diagnostic_brake_set.pseudo.c) | 153 | 30 | 14 | `pcm_diagnostic_brake_set` |
| [E99E](nodes/service/E99E.json) | [diagnostic brake clear](../Semantically%20structured%20pseudo-source/modules/service/E99E_diagnostic_brake_clear.pseudo.c) | 162 | 33 | 17 | `pcm_diagnostic_brake_clear` |
| [EA40](nodes/service/EA40.json) | [diagnostic battery 52](../Semantically%20structured%20pseudo-source/modules/service/EA40_diagnostic_battery_52.pseudo.c) | 60 | 12 | 4 | `pcm_diagnostic_battery_52` |
| [EA7C](nodes/service/EA7C.json) | [diagnostic battery 53](../Semantically%20structured%20pseudo-source/modules/service/EA7C_diagnostic_battery_53.pseudo.c) | 53 | 12 | 4 | `pcm_diagnostic_battery_53` |
| [EAB1](nodes/service/EAB1.json) | [diagnostic trans temp adc low](../Semantically%20structured%20pseudo-source/modules/service/EAB1_diagnostic_trans_temp_adc_low.pseudo.c) | 51 | 11 | 3 | `pcm_diagnostic_trans_temp_adc_low` |
| [EAE4](nodes/service/EAE4.json) | [diagnostic trans temp adc high](../Semantically%20structured%20pseudo-source/modules/service/EAE4_diagnostic_trans_temp_adc_high.pseudo.c) | 51 | 11 | 3 | `pcm_diagnostic_trans_temp_adc_high` |
| [EB17](nodes/service/EB17.json) | [diagnostic reserved eb17](../Semantically%20structured%20pseudo-source/modules/service/EB17_diagnostic_reserved_eb17.pseudo.c) | 1 | 0 | 0 | — |
| [EB18](nodes/service/EB18.json) | [diagnostic reserved eb18](../Semantically%20structured%20pseudo-source/modules/service/EB18_diagnostic_reserved_eb18.pseudo.c) | 1 | 0 | 0 | — |
| [EB19](nodes/service/EB19.json) | [diagnostic baro adc high](../Semantically%20structured%20pseudo-source/modules/service/EB19_diagnostic_baro_adc_high.pseudo.c) | 52 | 11 | 3 | `pcm_diagnostic_baro_adc_high` |
| [EB4D](nodes/service/EB4D.json) | [diagnostic baro adc low](../Semantically%20structured%20pseudo-source/modules/service/EB4D_diagnostic_baro_adc_low.pseudo.c) | 52 | 11 | 3 | `pcm_diagnostic_baro_adc_low` |
| [EB81](nodes/service/EB81.json) | [diagnostic engine speed](../Semantically%20structured%20pseudo-source/modules/service/EB81_diagnostic_engine_speed.pseudo.c) | 63 | 13 | 3 | `pcm_resident_diag_eb81` |
| [EBC0](nodes/service/EBC0.json) | [diagnostic output speed](../Semantically%20structured%20pseudo-source/modules/service/EBC0_diagnostic_output_speed.pseudo.c) | 109 | 22 | 5 | `pcm_resident_diag_ebc0` |
| [EC2D](nodes/service/EC2D.json) | [diagnostic current error](../Semantically%20structured%20pseudo-source/modules/service/EC2D_diagnostic_current_error.pseudo.c) | 76 | 16 | 5 | `pcm_diagnostic_current_error` |
| [EC79](nodes/service/EC79.json) | [diagnostic battery compensated](../Semantically%20structured%20pseudo-source/modules/service/EC79_diagnostic_battery_compensated.pseudo.c) | 83 | 21 | 3 | `pcm_diagnostic_battery_compensated` |
| [ECCC](nodes/service/ECCC.json) | [diagnostic request pattern](../Semantically%20structured%20pseudo-source/modules/service/ECCC_diagnostic_request_pattern.pseudo.c) | 51 | 11 | 4 | `pcm_resident_diag_eccc` |
| [ECFF](nodes/service/ECFF.json) | [diagnostic transmission temperature](../Semantically%20structured%20pseudo-source/modules/service/ECFF_diagnostic_transmission_temperature.pseudo.c) | 64 | 12 | 3 | `pcm_diagnostic_transmission_temperature` |
| [ED3F](nodes/service/ED3F.json) | [diagnostic solenoid 81](../Semantically%20structured%20pseudo-source/modules/service/ED3F_diagnostic_solenoid_81.pseudo.c) | 65 | 14 | 5 | `pcm_diagnostic_solenoid_81` |
| [ED80](nodes/service/ED80.json) | [diagnostic solenoid 82](../Semantically%20structured%20pseudo-source/modules/service/ED80_diagnostic_solenoid_82.pseudo.c) | 65 | 14 | 5 | `pcm_diagnostic_solenoid_82` |
| [EDC1](nodes/service/EDC1.json) | [diagnostic solenoid 83](../Semantically%20structured%20pseudo-source/modules/service/EDC1_diagnostic_solenoid_83.pseudo.c) | 65 | 14 | 5 | `pcm_diagnostic_solenoid_83` |
| [EE02](nodes/service/EE02.json) | [diagnostic tcc slip](../Semantically%20structured%20pseudo-source/modules/service/EE02_diagnostic_tcc_slip.pseudo.c) | 93 | 20 | 5 | `pcm_diagnostic_tcc_slip` |
| [EE5F](nodes/service/EE5F.json) | [diagnostic reserved ee5f](../Semantically%20structured%20pseudo-source/modules/service/EE5F_diagnostic_reserved_ee5f.pseudo.c) | 1 | 0 | 0 | — |
| [EE60](nodes/service/EE60.json) | [diagnostic reserved ee60](../Semantically%20structured%20pseudo-source/modules/service/EE60_diagnostic_reserved_ee60.pseudo.c) | 1 | 0 | 0 | — |
| [EE61](nodes/service/EE61.json) | [diagnostic top gear slip](../Semantically%20structured%20pseudo-source/modules/service/EE61_diagnostic_top_gear_slip.pseudo.c) | 91 | 20 | 5 | `pcm_diagnostic_top_gear_slip` |
| [EEBC](nodes/service/EEBC.json) | [diagnostic tcc released slip](../Semantically%20structured%20pseudo-source/modules/service/EEBC_diagnostic_tcc_released_slip.pseudo.c) | 111 | 25 | 4 | `pcm_diagnostic_tcc_released_slip` |
| [EF2B](nodes/service/EF2B.json) | [diagnostic turbine speed](../Semantically%20structured%20pseudo-source/modules/service/EF2B_diagnostic_turbine_speed.pseudo.c) | 93 | 20 | 3 | `pcm_resident_diag_ef2b` |
| [EF88](nodes/service/EF88.json) | [diagnostic ratio invalid](../Semantically%20structured%20pseudo-source/modules/service/EF88_diagnostic_ratio_invalid.pseudo.c) | 167 | 37 | 5 | `pcm_diagnostic_ratio_invalid` |
| [F02F](nodes/service/F02F.json) | [diagnostic ratio lowgear](../Semantically%20structured%20pseudo-source/modules/service/F02F_diagnostic_ratio_lowgear.pseudo.c) | 126 | 29 | 5 | `pcm_diagnostic_ratio_lowgear` |
| [F0AD](nodes/service/F0AD.json) | [diagnostic ratio highgear](../Semantically%20structured%20pseudo-source/modules/service/F0AD_diagnostic_ratio_highgear.pseudo.c) | 132 | 31 | 5 | `pcm_diagnostic_ratio_highgear` |
| [F326](nodes/service/F326.json) | [retained checksum](../Semantically%20structured%20pseudo-source/modules/service/F326_retained_checksum.pseudo.c) | 13 | 1 | 0 | `pcm_diagnostic_checksum` |
| [F333](nodes/service/F333.json) | [diagnostic clear engine](../Semantically%20structured%20pseudo-source/modules/service/F333_diagnostic_clear_engine.pseudo.c) | 68 | 11 | 14 | `pcm_diagnostic_clear_engine` |
| [F380](nodes/service/F380.json) | [diagnostic clear transmission](../Semantically%20structured%20pseudo-source/modules/service/F380_diagnostic_clear_transmission.pseudo.c) | 91 | 6 | 29 | `pcm_diagnostic_clear_transmission` |
| [F64E](nodes/service/F64E.json) | [service status](../Semantically%20structured%20pseudo-source/modules/service/F64E_service_status.pseudo.c) | 41 | 7 | 2 | `pcm_serial_service`, `pcm_service_status` |
| [F677](nodes/service/F677.json) | [service transmission](../Semantically%20structured%20pseudo-source/modules/service/F677_service_transmission.pseudo.c) | 158 | 24 | 12 | `pcm_service_transmission` |
| [F715](nodes/service/F715.json) | [service engine](../Semantically%20structured%20pseudo-source/modules/service/F715_service_engine.pseudo.c) | 36 | 7 | 3 | `pcm_service_engine` |
| [F739](nodes/service/F739.json) | [service clear](../Semantically%20structured%20pseudo-source/modules/service/F739_service_clear.pseudo.c) | 49 | 10 | 4 | `pcm_service_clear` |
| [F76A](nodes/service/F76A.json) | [service cleanup](../Semantically%20structured%20pseudo-source/modules/service/F76A_service_cleanup.pseudo.c) | 23 | 5 | 3 | `pcm_service_cleanup` |

## Slots

| ID | Semantic module | Bytes | Reads | Writes | Legacy symbols |
|---|---|---:|---:|---:|---|
| [7AA6](nodes/slots/7AA6.json) | [slot 00](../Semantically%20structured%20pseudo-source/modules/slots/7AA6_slot_00.pseudo.c) | 7 | 0 | 0 | `pcm_slot_00` |
| [7AAD](nodes/slots/7AAD.json) | [slot 01](../Semantically%20structured%20pseudo-source/modules/slots/7AAD_slot_01.pseudo.c) | 10 | 0 | 0 | `pcm_slot_01` |
| [7AB7](nodes/slots/7AB7.json) | [slot 02](../Semantically%20structured%20pseudo-source/modules/slots/7AB7_slot_02.pseudo.c) | 6 | 0 | 0 | `pcm_slot_02` |
| [7ABD](nodes/slots/7ABD.json) | [slot 03](../Semantically%20structured%20pseudo-source/modules/slots/7ABD_slot_03.pseudo.c) | 10 | 0 | 0 | `pcm_slot_03` |
| [7AC7](nodes/slots/7AC7.json) | [slot 04](../Semantically%20structured%20pseudo-source/modules/slots/7AC7_slot_04.pseudo.c) | 60 | 6 | 3 | `pcm_slot_04` |
| [7B03](nodes/slots/7B03.json) | [slot 05](../Semantically%20structured%20pseudo-source/modules/slots/7B03_slot_05.pseudo.c) | 17 | 1 | 0 | `pcm_slot_05` |
| [7B14](nodes/slots/7B14.json) | [slot 06](../Semantically%20structured%20pseudo-source/modules/slots/7B14_slot_06.pseudo.c) | 7 | 0 | 0 | `pcm_slot_06` |
| [7B1B](nodes/slots/7B1B.json) | [slot 07](../Semantically%20structured%20pseudo-source/modules/slots/7B1B_slot_07.pseudo.c) | 16 | 0 | 0 | `pcm_slot_07` |
| [7B2B](nodes/slots/7B2B.json) | [slot 08](../Semantically%20structured%20pseudo-source/modules/slots/7B2B_slot_08.pseudo.c) | 4 | 0 | 0 | `pcm_slot_08` |
| [7B2F](nodes/slots/7B2F.json) | [slot 09](../Semantically%20structured%20pseudo-source/modules/slots/7B2F_slot_09.pseudo.c) | 10 | 0 | 0 | `pcm_slot_09` |
| [7B39](nodes/slots/7B39.json) | [slot 0a](../Semantically%20structured%20pseudo-source/modules/slots/7B39_slot_0a.pseudo.c) | 4 | 0 | 0 | `pcm_slot_0a` |
| [7B3D](nodes/slots/7B3D.json) | [slot 0b](../Semantically%20structured%20pseudo-source/modules/slots/7B3D_slot_0b.pseudo.c) | 7 | 0 | 0 | `pcm_slot_0b` |
| [7B44](nodes/slots/7B44.json) | [slot 0c](../Semantically%20structured%20pseudo-source/modules/slots/7B44_slot_0c.pseudo.c) | 4 | 0 | 0 | `pcm_slot_0c` |
| [7B48](nodes/slots/7B48.json) | [slot 0d](../Semantically%20structured%20pseudo-source/modules/slots/7B48_slot_0d.pseudo.c) | 10 | 0 | 0 | `pcm_slot_0d` |
| [7B52](nodes/slots/7B52.json) | [slot 0e](../Semantically%20structured%20pseudo-source/modules/slots/7B52_slot_0e.pseudo.c) | 8 | 2 | 1 | `pcm_slot_0e` |
| [7B5A](nodes/slots/7B5A.json) | [slot f entry](../Semantically%20structured%20pseudo-source/modules/slots/7B5A_slot_f_entry.pseudo.c) | 6 | 0 | 0 | `pcm_slot_0f` |
| [7B60](nodes/slots/7B60.json) | [slot f finish](../Semantically%20structured%20pseudo-source/modules/slots/7B60_slot_f_finish.pseudo.c) | 13 | 1 | 1 | `pcm_slot_0f_finish` |
| [F5CF](nodes/slots/F5CF.json) | [slot 03 hook](../Semantically%20structured%20pseudo-source/modules/slots/F5CF_slot_03_hook.pseudo.c) | 13 | 1 | 1 | — |

## Spark

| ID | Semantic module | Bytes | Reads | Writes | Legacy symbols |
|---|---|---:|---:|---:|---|
| [A466](nodes/spark/A466.json) | [spark load](../Semantically%20structured%20pseudo-source/modules/spark/A466_spark_load.pseudo.c) | 77 | 5 | 3 | `pcm_spark_build`, `pcm_spark_control`, `pcm_spark_load`, `pcm_spark_prepare`, `pcm_spark_publish` |
| [A4B3](nodes/spark/A4B3.json) | [spark map check](../Semantically%20structured%20pseudo-source/modules/spark/A4B3_spark_map_check.pseudo.c) | 57 | 14 | 6 | `pcm_spark_map_check` |
| [A4EC](nodes/spark/A4EC.json) | [reference run admission](../Semantically%20structured%20pseudo-source/modules/spark/A4EC_reference_run_admission.pseudo.c) | 203 | 29 | 19 | `pcm_spark_admit` |
| [A581](nodes/spark/A581.json) | [fuel running qualifier](../Semantically%20structured%20pseudo-source/modules/spark/A581_fuel_running_qualifier.pseudo.c) | 26 | 5 | 2 | `pcm_spark_fuel_admit` |
| [A5C6](nodes/spark/A5C6.json) | [missing reference trap](../Semantically%20structured%20pseudo-source/modules/spark/A5C6_missing_reference_trap.pseudo.c) | 18 | 3 | 4 | `pcm_spark_timeout` |
| [A5E5](nodes/spark/A5E5.json) | [period sample coordinates](../Semantically%20structured%20pseudo-source/modules/spark/A5E5_period_sample_coordinates.pseudo.c) | 69 | 4 | 6 | `pcm_spark_coordinates`, `pcm_spark_period_sample`, `pcm_spark_precompute` |
| [A62A](nodes/spark/A62A.json) | [rpm filter producers](../Semantically%20structured%20pseudo-source/modules/spark/A62A_rpm_filter_producers.pseudo.c) | 93 | 8 | 7 | `pcm_spark_rpm_filters` |
| [A687](nodes/spark/A687.json) | [adaptive period terms](../Semantically%20structured%20pseudo-source/modules/spark/A687_adaptive_period_terms.pseudo.c) | 121 | 16 | 6 | `pcm_spark_period_terms`, `pcm_spark_reference_term` |
| [A700](nodes/spark/A700.json) | [spark base](../Semantically%20structured%20pseudo-source/modules/spark/A700_spark_base.pseudo.c) | 45 | 6 | 3 | `pcm_spark_base`, `pcm_spark_calculate`, `pcm_spark_composite`, `pcm_spark_terms` |
| [A72D](nodes/spark/A72D.json) | [spark coolant](../Semantically%20structured%20pseudo-source/modules/spark/A72D_spark_coolant.pseudo.c) | 55 | 9 | 1 | `pcm_spark_coolant` |
| [A764](nodes/spark/A764.json) | [spark altitude](../Semantically%20structured%20pseudo-source/modules/spark/A764_spark_altitude.pseudo.c) | 22 | 3 | 1 | `pcm_spark_altitude` |
| [A77A](nodes/spark/A77A.json) | [low octane retard](../Semantically%20structured%20pseudo-source/modules/spark/A77A_low_octane_retard.pseudo.c) | 24 | 3 | 1 | `pcm_low_octane_retard` |
| [A792](nodes/spark/A792.json) | [spark egr](../Semantically%20structured%20pseudo-source/modules/spark/A792_spark_egr.pseudo.c) | 69 | 8 | 1 | `pcm_spark_egr` |
| [A7D7](nodes/spark/A7D7.json) | [spark sum](../Semantically%20structured%20pseudo-source/modules/spark/A7D7_spark_sum.pseudo.c) | 71 | 13 | 1 | `pcm_spark_sum` |
| [A81E](nodes/spark/A81E.json) | [spark mat effect](../Semantically%20structured%20pseudo-source/modules/spark/A81E_spark_mat_effect.pseudo.c) | 48 | 7 | 3 | `pcm_spark_mat_effect` |
| [A84E](nodes/spark/A84E.json) | [spark idle](../Semantically%20structured%20pseudo-source/modules/spark/A84E_spark_idle.pseudo.c) | 184 | 27 | 6 | `pcm_spark_idle`, `pcm_spark_modifiers` |
| [A906](nodes/spark/A906.json) | [spark transient](../Semantically%20structured%20pseudo-source/modules/spark/A906_spark_transient.pseudo.c) | 116 | 21 | 5 | `pcm_spark_transient` |
| [A97A](nodes/spark/A97A.json) | [spark decel](../Semantically%20structured%20pseudo-source/modules/spark/A97A_spark_decel.pseudo.c) | 102 | 19 | 6 | `pcm_spark_decel` |
| [A9E0](nodes/spark/A9E0.json) | [spark extension](../Semantically%20structured%20pseudo-source/modules/spark/A9E0_spark_extension.pseudo.c) | 7 | 1 | 0 | `pcm_spark_command`, `pcm_spark_extension` |
| [A9E7](nodes/spark/A9E7.json) | [spark override](../Semantically%20structured%20pseudo-source/modules/spark/A9E7_spark_override.pseudo.c) | 51 | 11 | 3 | `pcm_spark_override` |
| [AA1A](nodes/spark/AA1A.json) | [spark upper limit](../Semantically%20structured%20pseudo-source/modules/spark/AA1A_spark_upper_limit.pseudo.c) | 25 | 5 | 2 | `pcm_spark_upper_limit` |
| [AA33](nodes/spark/AA33.json) | [knock burst](../Semantically%20structured%20pseudo-source/modules/spark/AA33_knock_burst.pseudo.c) | 78 | 17 | 5 | `pcm_knock_burst`, `pcm_knock_corrections` |
| [AA81](nodes/spark/AA81.json) | [knock retard](../Semantically%20structured%20pseudo-source/modules/spark/AA81_knock_retard.pseudo.c) | 91 | 16 | 3 | `pcm_knock_retard` |
| [AADC](nodes/spark/AADC.json) | [spark lower limit](../Semantically%20structured%20pseudo-source/modules/spark/AADC_spark_lower_limit.pseudo.c) | 62 | 13 | 1 | `pcm_spark_lower_limit` |
| [AB1A](nodes/spark/AB1A.json) | [spark service](../Semantically%20structured%20pseudo-source/modules/spark/AB1A_spark_service.pseudo.c) | 42 | 7 | 2 | `pcm_spark_service` |
| [AB44](nodes/spark/AB44.json) | [spark convert](../Semantically%20structured%20pseudo-source/modules/spark/AB44_spark_convert.pseudo.c) | 62 | 9 | 3 | `pcm_spark_convert`, `pcm_spark_output` |
| [AB62](nodes/spark/AB62.json) | [spark output extension](../Semantically%20structured%20pseudo-source/modules/spark/AB62_spark_output_extension.pseudo.c) | 7 | 1 | 0 | `pcm_spark_output_extension` |
| [AB89](nodes/spark/AB89.json) | [spark handoff](../Semantically%20structured%20pseudo-source/modules/spark/AB89_spark_handoff.pseudo.c) | 66 | 9 | 5 | `pcm_spark_handoff` |
| [ABCB](nodes/spark/ABCB.json) | [est qualification monitor](../Semantically%20structured%20pseudo-source/modules/spark/ABCB_est_qualification_monitor.pseudo.c) | 134 | 25 | 14 | `pcm_spark_monitor` |
| [AC51](nodes/spark/AC51.json) | [alternate rpm and shared exit](../Semantically%20structured%20pseudo-source/modules/spark/AC51_alternate_rpm_and_shared_exit.pseudo.c) | 86 | 6 | 8 | `pcm_alternate_rpm`, `pcm_spark_alternate` |
| [CA6B](nodes/spark/CA6B.json) | [mat pe knock gains](../Semantically%20structured%20pseudo-source/modules/spark/CA6B_mat_pe_knock_gains.pseudo.c) | 169 | 20 | 7 | `pcm_knock_gains`, `pcm_spark_auxiliary`, `pcm_spark_mat`, `pcm_spark_pe` |
| [CE10](nodes/spark/CE10.json) | [low octane learn](../Semantically%20structured%20pseudo-source/modules/spark/CE10_low_octane_learn.pseudo.c) | 108 | 22 | 7 | `pcm_low_octane_learn` |
| [CEBB](nodes/spark/CEBB.json) | [knock decay](../Semantically%20structured%20pseudo-source/modules/spark/CEBB_knock_decay.pseudo.c) | 32 | 4 | 1 | `pcm_knock_decay` |

## Startup

| ID | Semantic module | Bytes | Reads | Writes | Legacy symbols |
|---|---|---:|---:|---:|---|
| [7100](nodes/startup/7100.json) | [reset prelude](../Semantically%20structured%20pseudo-source/modules/startup/7100_reset_prelude.pseudo.c) | 43 | 1 | 8 | `pcm_reset_cpu`, `pcm_reset_entry` |
| [712B](nodes/startup/712B.json) | [output initialization](../Semantically%20structured%20pseudo-source/modules/startup/712B_output_initialization.pseudo.c) | 57 | 3 | 4 | `pcm_reset_outputs` |
| [7164](nodes/startup/7164.json) | [working ram initialization](../Semantically%20structured%20pseudo-source/modules/startup/7164_working_ram_initialization.pseudo.c) | 38 | 0 | 1 | `pcm_reset_ram`, `pcm_serial_clear_ram` |
| [718A](nodes/startup/718A.json) | [sampling factory admission](../Semantically%20structured%20pseudo-source/modules/startup/718A_sampling_factory_admission.pseudo.c) | 57 | 6 | 4 | `pcm_factory_admit`, `pcm_reset_sensors` |
| [71C3](nodes/startup/71C3.json) | [retained validation recovery](../Semantically%20structured%20pseudo-source/modules/startup/71C3_retained_validation_recovery.pseudo.c) | 464 | 70 | 41 | `pcm_boot_adaptive_validate`, `pcm_boot_recovery`, `pcm_boot_retained_validate`, `pcm_boot_rom_validate`, `pcm_reset_retained` |
| [7393](nodes/startup/7393.json) | [controller seeds](../Semantically%20structured%20pseudo-source/modules/startup/7393_controller_seeds.pseudo.c) | 158 | 19 | 22 | `pcm_reset_controllers` |
| [7431](nodes/startup/7431.json) | [post controller seeds](../Semantically%20structured%20pseudo-source/modules/startup/7431_post_controller_seeds.pseudo.c) | 40 | 2 | 7 | `pcm_reset_serial` |
| [7459](nodes/startup/7459.json) | [initial timer arm](../Semantically%20structured%20pseudo-source/modules/startup/7459_initial_timer_arm.pseudo.c) | 19 | 1 | 3 | `pcm_reset_timers`, `pcm_timer_arm` |
| [74D3](nodes/startup/74D3.json) | [controller baselines](../Semantically%20structured%20pseudo-source/modules/startup/74D3_controller_baselines.pseudo.c) | 23 | 0 | 3 | `pcm_controller_baselines` |

## System

| ID | Semantic module | Bytes | Reads | Writes | Legacy symbols |
|---|---|---:|---:|---:|---|
| [746C](nodes/system/746C.json) | [foreground refresh wait](../Semantically%20structured%20pseudo-source/modules/system/746C_foreground_refresh_wait.pseudo.c) | 103 | 14 | 13 | `pcm_background_pass`, `pcm_ram_refresh`, `pcm_stack_watermark` |
| [7AA5](nodes/system/7AA5.json) \* | [alternate control stubs](../Semantically%20structured%20pseudo-source/modules/system/7AA5_alternate_control_stubs.pseudo.c) | 12 | 0 | 0 | — |
| [CC35](nodes/system/CC35.json) | [slow register service](../Semantically%20structured%20pseudo-source/modules/system/CC35_slow_register_service.pseudo.c) | 71 | 9 | 7 | `pcm_slow_register_service` |
| [F2AA](nodes/system/F2AA.json) | [rom checksum](../Semantically%20structured%20pseudo-source/modules/system/F2AA_rom_checksum.pseudo.c) | 83 | 9 | 2 | `pcm_rom_checksum` |
| [F2FD](nodes/system/F2FD.json) | [ram clear](../Semantically%20structured%20pseudo-source/modules/system/F2FD_ram_clear.pseudo.c) | 41 | 0 | 5 | `pcm_ram_clear` |
| [FA5B](nodes/system/FA5B.json) | [factory cycle](../Semantically%20structured%20pseudo-source/modules/system/FA5B_factory_cycle.pseudo.c) | 40 | 2 | 0 | `pcm_factory_cycle` |
| [FA83](nodes/system/FA83.json) | [factory dispatch](../Semantically%20structured%20pseudo-source/modules/system/FA83_factory_dispatch.pseudo.c) | 28 | 2 | 2 | — |
| [FA9F](nodes/system/FA9F.json) | [factory call](../Semantically%20structured%20pseudo-source/modules/system/FA9F_factory_call.pseudo.c) | 10 | 2 | 1 | `pcm_factory_call` |
| [FAA9](nodes/system/FAA9.json) | [factory upload](../Semantically%20structured%20pseudo-source/modules/system/FAA9_factory_upload.pseudo.c) | 33 | 4 | 3 | `pcm_factory_upload` |
| [FACA](nodes/system/FACA.json) | [factory outputs](../Semantically%20structured%20pseudo-source/modules/system/FACA_factory_outputs.pseudo.c) | 128 | 4 | 9 | `pcm_factory_outputs` |
| [FB4A](nodes/system/FB4A.json) | [factory publish](../Semantically%20structured%20pseudo-source/modules/system/FB4A_factory_publish.pseudo.c) | 138 | 6 | 19 | — |
| [FBD4](nodes/system/FBD4.json) | [factory wait](../Semantically%20structured%20pseudo-source/modules/system/FBD4_factory_wait.pseudo.c) | 2 | 0 | 0 | — |
| [FBD6](nodes/system/FBD6.json) | [factory delay return](../Semantically%20structured%20pseudo-source/modules/system/FBD6_factory_delay_return.pseudo.c) | 1 | 0 | 0 | — |

## Transmission

| ID | Semantic module | Bytes | Reads | Writes | Legacy symbols |
|---|---|---:|---:|---:|---|
| [7C13](nodes/transmission/7C13.json) | [current control](../Semantically%20structured%20pseudo-source/modules/transmission/7C13_current_control.pseudo.c) | 270 | 37 | 14 | `pcm_current_control` |
| [ACA7](nodes/transmission/ACA7.json) | [shift lamp](../Semantically%20structured%20pseudo-source/modules/transmission/ACA7_shift_lamp.pseudo.c) | 259 | 37 | 8 | `pcm_shift_lamp` |
| [ADAA](nodes/transmission/ADAA.json) | [tcc nonelectronic](../Semantically%20structured%20pseudo-source/modules/transmission/ADAA_tcc_nonelectronic.pseudo.c) | 61 | 8 | 1 | `pcm_tcc_non_electronic`, `pcm_tcc_nonelectronic` |
| [ADE7](nodes/transmission/ADE7.json) | [tcc nonelectronic qualify](../Semantically%20structured%20pseudo-source/modules/transmission/ADE7_tcc_nonelectronic_qualify.pseudo.c) | 117 | 19 | 4 | — |
| [AE85](nodes/transmission/AE85.json) | [transmission input dispatch](../Semantically%20structured%20pseudo-source/modules/transmission/AE85_transmission_input_dispatch.pseudo.c) | 31 | 0 | 0 | `pcm_serial_service_poll`, `pcm_transmission_input`, `pcm_transmission_input_prefix`, `pcm_transmission_input_resident` |
| [AEA4](nodes/transmission/AEA4.json) | [resident input aea4](../Semantically%20structured%20pseudo-source/modules/transmission/AEA4_resident_input_aea4.pseudo.c) | 364 | 53 | 30 | `pcm_resident_input_aea4` |
| [B018](nodes/transmission/B018.json) | [resident input b018](../Semantically%20structured%20pseudo-source/modules/transmission/B018_resident_input_b018.pseudo.c) | 108 | 16 | 8 | `pcm_resident_input_b018` |
| [B089](nodes/transmission/B089.json) | [transmission input faults](../Semantically%20structured%20pseudo-source/modules/transmission/B089_transmission_input_faults.pseudo.c) | 91 | 7 | 2 | `pcm_resident_input_b089` |
| [B0E4](nodes/transmission/B0E4.json) | [transmission throttle](../Semantically%20structured%20pseudo-source/modules/transmission/B0E4_transmission_throttle.pseudo.c) | 200 | 40 | 11 | `pcm_transmission_throttle` |
| [B1F0](nodes/transmission/B1F0.json) | [resident input b1f0](../Semantically%20structured%20pseudo-source/modules/transmission/B1F0_resident_input_b1f0.pseudo.c) | 76 | 9 | 5 | `pcm_resident_input_b1f0` |
| [B23C](nodes/transmission/B23C.json) | [resident input b23c](../Semantically%20structured%20pseudo-source/modules/transmission/B23C_resident_input_b23c.pseudo.c) | 118 | 15 | 5 | `pcm_resident_input_b23c` |
| [B2B2](nodes/transmission/B2B2.json) | [resident gear ratio](../Semantically%20structured%20pseudo-source/modules/transmission/B2B2_resident_gear_ratio.pseudo.c) | 23 | 5 | 0 | `pcm_resident_gear_ratio` |
| [B2C9](nodes/transmission/B2C9.json) | [resident speed ratio](../Semantically%20structured%20pseudo-source/modules/transmission/B2C9_resident_speed_ratio.pseudo.c) | 36 | 8 | 3 | `pcm_resident_speed_ratio` |
| [B2ED](nodes/transmission/B2ED.json) | [resident temperature class](../Semantically%20structured%20pseudo-source/modules/transmission/B2ED_resident_temperature_class.pseudo.c) | 44 | 6 | 3 | `pcm_resident_temperature_class` |
| [B32D](nodes/transmission/B32D.json) | [shift control](../Semantically%20structured%20pseudo-source/modules/transmission/B32D_shift_control.pseudo.c) | 7 | 0 | 0 | `pcm_shift_control` |
| [B334](nodes/transmission/B334.json) | [transmission movement](../Semantically%20structured%20pseudo-source/modules/transmission/B334_transmission_movement.pseudo.c) | 51 | 12 | 4 | `pcm_transmission_movement` |
| [B367](nodes/transmission/B367.json) | [shift observation](../Semantically%20structured%20pseudo-source/modules/transmission/B367_shift_observation.pseudo.c) | 331 | 58 | 37 | `pcm_shift_observation` |
| [B4B2](nodes/transmission/B4B2.json) | [shift learning reasons](../Semantically%20structured%20pseudo-source/modules/transmission/B4B2_shift_learning_reasons.pseudo.c) | 185 | 36 | 4 | `pcm_shift_learning_reasons` |
| [B56B](nodes/transmission/B56B.json) | [resident pressure group](../Semantically%20structured%20pseudo-source/modules/transmission/B56B_resident_pressure_group.pseudo.c) | 28 | 1 | 0 | `pcm_pressure_tcc`, `pcm_resident_pressure_group` |
| [B587](nodes/transmission/B587.json) | [resident pressure main](../Semantically%20structured%20pseudo-source/modules/transmission/B587_resident_pressure_main.pseudo.c) | 121 | 15 | 0 | `pcm_resident_pressure_main` |
| [B600](nodes/transmission/B600.json) | [pressure temperature surface](../Semantically%20structured%20pseudo-source/modules/transmission/B600_pressure_temperature_surface.pseudo.c) | 128 | 15 | 8 | — |
| [B680](nodes/transmission/B680.json) | [pressure shape and modifiers](../Semantically%20structured%20pseudo-source/modules/transmission/B680_pressure_shape_and_modifiers.pseudo.c) | 104 | 10 | 0 | — |
| [B6E8](nodes/transmission/B6E8.json) | [pressure speed floor](../Semantically%20structured%20pseudo-source/modules/transmission/B6E8_pressure_speed_floor.pseudo.c) | 102 | 14 | 9 | — |
| [B74E](nodes/transmission/B74E.json) | [pressure engagement](../Semantically%20structured%20pseudo-source/modules/transmission/B74E_pressure_engagement.pseudo.c) | 231 | 37 | 16 | — |
| [B835](nodes/transmission/B835.json) | [pressure finalize](../Semantically%20structured%20pseudo-source/modules/transmission/B835_pressure_finalize.pseudo.c) | 88 | 10 | 5 | — |
| [B88D](nodes/transmission/B88D.json) | [pressure modifiers](../Semantically%20structured%20pseudo-source/modules/transmission/B88D_pressure_modifiers.pseudo.c) | 144 | 17 | 2 | `pcm_pressure_modifiers` |
| [B91D](nodes/transmission/B91D.json) | [pressure adaptive cell](../Semantically%20structured%20pseudo-source/modules/transmission/B91D_pressure_adaptive_cell.pseudo.c) | 68 | 11 | 3 | `pcm_pressure_adaptive_cell` |
| [B99F](nodes/transmission/B99F.json) | [transmission adaptive restore](../Semantically%20structured%20pseudo-source/modules/transmission/B99F_transmission_adaptive_restore.pseudo.c) | 79 | 10 | 7 | `pcm_transmission_adaptive_restore` |
| [B9EE](nodes/transmission/B9EE.json) | [transmission adaptive reset](../Semantically%20structured%20pseudo-source/modules/transmission/B9EE_transmission_adaptive_reset.pseudo.c) | 68 | 8 | 7 | `pcm_transmission_adaptive_reset` |
| [BA38](nodes/transmission/BA38.json) | [pressure learning count](../Semantically%20structured%20pseudo-source/modules/transmission/BA38_pressure_learning_count.pseudo.c) | 39 | 7 | 3 | `pcm_pressure_learning_count` |
| [BA65](nodes/transmission/BA65.json) | [shift adaptive learning](../Semantically%20structured%20pseudo-source/modules/transmission/BA65_shift_adaptive_learning.pseudo.c) | 94 | 16 | 7 | `pcm_shift_adaptive_learning` |
| [BAC3](nodes/transmission/BAC3.json) | [shift learning classification](../Semantically%20structured%20pseudo-source/modules/transmission/BAC3_shift_learning_classification.pseudo.c) | 159 | 33 | 5 | — |
| [BB62](nodes/transmission/BB62.json) | [shift learning cells](../Semantically%20structured%20pseudo-source/modules/transmission/BB62_shift_learning_cells.pseudo.c) | 217 | 25 | 7 | — |
| [BC77](nodes/transmission/BC77.json) | [pressure shift reduction](../Semantically%20structured%20pseudo-source/modules/transmission/BC77_pressure_shift_reduction.pseudo.c) | 79 | 14 | 2 | `pcm_pressure_shift_reduction` |
| [BCC6](nodes/transmission/BCC6.json) | [resident pressure shape](../Semantically%20structured%20pseudo-source/modules/transmission/BCC6_resident_pressure_shape.pseudo.c) | 67 | 11 | 5 | `pcm_resident_pressure_shape` |
| [BD09](nodes/transmission/BD09.json) | [pressure shape ratio](../Semantically%20structured%20pseudo-source/modules/transmission/BD09_pressure_shape_ratio.pseudo.c) | 113 | 17 | 3 | — |
| [BD7A](nodes/transmission/BD7A.json) | [pressure shape timed](../Semantically%20structured%20pseudo-source/modules/transmission/BD7A_pressure_shape_timed.pseudo.c) | 159 | 20 | 4 | — |
| [BE19](nodes/transmission/BE19.json) | [pressure shape steady](../Semantically%20structured%20pseudo-source/modules/transmission/BE19_pressure_shape_steady.pseudo.c) | 30 | 3 | 2 | — |
| [BE5C](nodes/transmission/BE5C.json) | [pressure current reference](../Semantically%20structured%20pseudo-source/modules/transmission/BE5C_pressure_current_reference.pseudo.c) | 96 | 13 | 4 | `pcm_pressure_current_reference` |
| [BEBC](nodes/transmission/BEBC.json) | [tcc throttle events](../Semantically%20structured%20pseudo-source/modules/transmission/BEBC_tcc_throttle_events.pseudo.c) | 166 | 38 | 13 | `pcm_tcc_throttle_events` |
| [BF62](nodes/transmission/BF62.json) | [tcc event timers](../Semantically%20structured%20pseudo-source/modules/transmission/BF62_tcc_event_timers.pseudo.c) | 169 | 25 | 13 | `pcm_tcc_event_timers` |
| [C00B](nodes/transmission/C00B.json) | [resident tcc command](../Semantically%20structured%20pseudo-source/modules/transmission/C00B_resident_tcc_command.pseudo.c) | 94 | 15 | 12 | `pcm_resident_tcc_command` |
| [C069](nodes/transmission/C069.json) | [tcc apply approach](../Semantically%20structured%20pseudo-source/modules/transmission/C069_tcc_apply_approach.pseudo.c) | 154 | 22 | 10 | — |
| [C103](nodes/transmission/C103.json) | [tcc apply converged](../Semantically%20structured%20pseudo-source/modules/transmission/C103_tcc_apply_converged.pseudo.c) | 125 | 19 | 6 | — |
| [C180](nodes/transmission/C180.json) | [tcc release](../Semantically%20structured%20pseudo-source/modules/transmission/C180_tcc_release.pseudo.c) | 191 | 31 | 10 | — |
| [C23F](nodes/transmission/C23F.json) | [tcc command publish](../Semantically%20structured%20pseudo-source/modules/transmission/C23F_tcc_command_publish.pseudo.c) | 50 | 8 | 6 | — |
| [C271](nodes/transmission/C271.json) | [tcc base curve](../Semantically%20structured%20pseudo-source/modules/transmission/C271_tcc_base_curve.pseudo.c) | 101 | 12 | 7 | `pcm_tcc_base_curve` |
| [C40A](nodes/transmission/C40A.json) | [transmission spark coolant](../Semantically%20structured%20pseudo-source/modules/transmission/C40A_transmission_spark_coolant.pseudo.c) | 121 | 20 | 2 | `pcm_transmission_spark_coolant` |
| [C483](nodes/transmission/C483.json) | [resident input c483](../Semantically%20structured%20pseudo-source/modules/transmission/C483_resident_input_c483.pseudo.c) | 98 | 10 | 4 | `pcm_resident_input_c483` |
| [C4E5](nodes/transmission/C4E5.json) | [transmission spark](../Semantically%20structured%20pseudo-source/modules/transmission/C4E5_transmission_spark.pseudo.c) | 16 | 0 | 0 | `pcm_transmission_spark` |
| [C514](nodes/transmission/C514.json) | [transmission outputs](../Semantically%20structured%20pseudo-source/modules/transmission/C514_transmission_outputs.pseudo.c) | 91 | 18 | 6 | `pcm_transmission_outputs` |
| [C668](nodes/transmission/C668.json) | [transmission baro](../Semantically%20structured%20pseudo-source/modules/transmission/C668_transmission_baro.pseudo.c) | 83 | 16 | 1 | `pcm_speed_source`, `pcm_transmission_baro` |
| [C6BB](nodes/transmission/C6BB.json) | [tcc qualification](../Semantically%20structured%20pseudo-source/modules/transmission/C6BB_tcc_qualification.pseudo.c) | 502 | 103 | 34 | `pcm_tcc_qualification` |
| [C8D6](nodes/transmission/C8D6.json) | [transmission temperature input](../Semantically%20structured%20pseudo-source/modules/transmission/C8D6_transmission_temperature_input.pseudo.c) | 39 | 6 | 3 | `pcm_transmission_temperature_input` |
| [C8FD](nodes/transmission/C8FD.json) | [transmission temperature filter](../Semantically%20structured%20pseudo-source/modules/transmission/C8FD_transmission_temperature_filter.pseudo.c) | 109 | 23 | 6 | `pcm_transmission_temperature_filter` |
| [D4EB](nodes/transmission/D4EB.json) | [transmission gear select](../Semantically%20structured%20pseudo-source/modules/transmission/D4EB_transmission_gear_select.pseudo.c) | 204 | 20 | 10 | `pcm_transmission_d4eb_prefix`, `pcm_transmission_gear_select` |
| [D5B7](nodes/transmission/D5B7.json) | [transmission gear finalize](../Semantically%20structured%20pseudo-source/modules/transmission/D5B7_transmission_gear_finalize.pseudo.c) | 232 | 43 | 16 | `pcm_transmission_gear_finalize` |
| [D7E5](nodes/transmission/D7E5.json) | [transmission normal threshold](../Semantically%20structured%20pseudo-source/modules/transmission/D7E5_transmission_normal_threshold.pseudo.c) | 91 | 10 | 3 | `pcm_transmission_normal_threshold` |
| [D840](nodes/transmission/D840.json) | [transmission kickdown threshold](../Semantically%20structured%20pseudo-source/modules/transmission/D840_transmission_kickdown_threshold.pseudo.c) | 103 | 13 | 3 | `pcm_transmission_kickdown_threshold` |
| [D8A7](nodes/transmission/D8A7.json) | [transmission kickdown rpm](../Semantically%20structured%20pseudo-source/modules/transmission/D8A7_transmission_kickdown_rpm.pseudo.c) | 39 | 7 | 0 | `pcm_transmission_kickdown_rpm` |
| [D8CE](nodes/transmission/D8CE.json) | [transmission threshold select](../Semantically%20structured%20pseudo-source/modules/transmission/D8CE_transmission_threshold_select.pseudo.c) | 34 | 4 | 0 | `pcm_transmission_threshold_select` |
| [D8F0](nodes/transmission/D8F0.json) | [transmission fault threshold](../Semantically%20structured%20pseudo-source/modules/transmission/D8F0_transmission_fault_threshold.pseudo.c) | 14 | 2 | 0 | — |
| [D8FE](nodes/transmission/D8FE.json) | [transmission descriptor](../Semantically%20structured%20pseudo-source/modules/transmission/D8FE_transmission_descriptor.pseudo.c) | 48 | 5 | 0 | `pcm_transmission_descriptor` |
| [D92E](nodes/transmission/D92E.json) | [transmission temperature gain](../Semantically%20structured%20pseudo-source/modules/transmission/D92E_transmission_temperature_gain.pseudo.c) | 59 | 6 | 0 | `pcm_transmission_temperature_gain` |
| [D969](nodes/transmission/D969.json) | [pressure baro factor](../Semantically%20structured%20pseudo-source/modules/transmission/D969_pressure_baro_factor.pseudo.c) | 23 | 4 | 0 | `pcm_pressure_baro_factor` |
| [D980](nodes/transmission/D980.json) | [transmission cold offset](../Semantically%20structured%20pseudo-source/modules/transmission/D980_transmission_cold_offset.pseudo.c) | 55 | 5 | 0 | `pcm_transmission_cold_offset` |
| [D9B7](nodes/transmission/D9B7.json) | [transmission spark mode](../Semantically%20structured%20pseudo-source/modules/transmission/D9B7_transmission_spark_mode.pseudo.c) | 184 | 43 | 12 | `pcm_transmission_spark_mode` |
| [DA6F](nodes/transmission/DA6F.json) | [transmission range retard](../Semantically%20structured%20pseudo-source/modules/transmission/DA6F_transmission_range_retard.pseudo.c) | 115 | 21 | 5 | `pcm_transmission_range_retard` |
| [DAE2](nodes/transmission/DAE2.json) | [transmission shift retard](../Semantically%20structured%20pseudo-source/modules/transmission/DAE2_transmission_shift_retard.pseudo.c) | 257 | 48 | 10 | `pcm_transmission_shift_retard` |
| [E562](nodes/transmission/E562.json) | [transmission gear limit](../Semantically%20structured%20pseudo-source/modules/transmission/E562_transmission_gear_limit.pseudo.c) | 26 | 2 | 0 | `pcm_transmission_gear_limit` |
| [E58C](nodes/transmission/E58C.json) | [resident capture e58c](../Semantically%20structured%20pseudo-source/modules/transmission/E58C_resident_capture_e58c.pseudo.c) | 67 | 9 | 6 | `pcm_resident_capture_e58c` |
| [F131](nodes/transmission/F131.json) | [long shift diagnostic](../Semantically%20structured%20pseudo-source/modules/transmission/F131_long_shift_diagnostic.pseudo.c) | 172 | 27 | 7 | `pcm_long_shift_diagnostic` |
| [F1DD](nodes/transmission/F1DD.json) | [long shift qualification](../Semantically%20structured%20pseudo-source/modules/transmission/F1DD_long_shift_qualification.pseudo.c) | 48 | 13 | 0 | `pcm_long_shift_qualification` |

## Pending legacy mappings

The following host contracts have no admitted primary module.

- [pcm_delay_cycles](../pseudo-source/src/drivers/delay_cycles.c)
- [pcm_mask_irq](../pseudo-source/src/drivers/mask_irq.c)
- [pcm_read16](../pseudo-source/src/drivers/read16.c)
- [pcm_read8](../pseudo-source/src/drivers/read8.c)
- [pcm_reset_sequence](../pseudo-source/src/startup/reset_sequence.c)
- [pcm_run_task](../pseudo-source/src/kernel/run_task.c)
- [pcm_update8](../pseudo-source/src/drivers/update8.c)
- [pcm_write16](../pseudo-source/src/drivers/write16.c)
- [pcm_write8](../pseudo-source/src/drivers/write8.c)
