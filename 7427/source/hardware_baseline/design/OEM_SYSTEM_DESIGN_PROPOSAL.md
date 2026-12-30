# Native 7427 — proposed future controller roadmap

**Discussion draft 0.1 | 29 December 2026 | Native GM 16197427**

**Purpose of this review:** Decide what the new controller should inherit, improve, make configurable, or leave behind. This document is the agenda for that decision, not a finished specification or authorization to implement a change.

## 1. Executive proposal

Use the 7427 hardware as the platform for a genuinely configurable engine and powertrain controller. Begin with the [hardware-only foundation](../README.md), not the original operating system's calibration layout or module organization. The factory ROM is the minimum performance and behavior reference for every algorithmic change; it remains permanently intact as the experimental control.

The proposed controller should be capable of supporting different engines, fueling methods, ignition configurations, and manual or automatic transmission installations where the actual hardware permits. The earlier objective of configurable 1–8-cylinder support is a **design target to investigate**, not an established hardware capability. A single successful configuration must not define the limits of the architecture.

The first decision is **which work belongs in the new design**. Then we will design solutions for the gaps, decide their numerical precision and memory requirements, and only after a final review implement systems in the base firmware. No original calibration table sizes, RAM locations, or code structure are binding unless the hardware requires them.

### Principles for approval

- Retain the OEM functionality that makes the controller safe, reliable, diagnosable and useful.
- Preserve proven hardware transactions and good algorithms where they meet the new requirements. Do not rewrite merely for novelty.
- Redesign where the physical model, precision, workload, configurability or operating behavior can be improved.
- Make application-specific equipment configurable rather than building the entire controller around one vehicle.
- Remove obsolete mechanisms only from the **new derivative**, after addressing their dependencies. Preserve the OEM implementation and test evidence.
- Evaluate accuracy against factory execution, intended mathematics, ideal physical predictions and independent measured data. Compare equivalent calibration semantics separately from actual calibration values.
- Require equal or lower CPU workload and adequate execution margins under worst relevant operating and interrupt conditions. A better model that misses its command deadline is not an accepted improvement.

### Decision key

| Label | Preliminary intent |
|---|---|
| **KEEP** | Preserve the proven behavior or hardware interface; port with minimal change, subject to validation. It does not mean copying OEM addresses, bytes, or unqualified code. |
| **REWORK** | Retain the purpose but design a new implementation, model, data representation, or scheduling arrangement. |
| **OPTION** | Keep the capability available for supported equipment/configurations, not an unconditional dependency. |
| **OMIT** | Propose excluding the old mechanism from the future normal runtime. Its purpose/dependencies must be resolved; the OEM reference stays intact. |
| **HOLD** | Insufficient evidence or a substantive decision remains; do not assume omission, incompatibility, or successful operation. |

The draft contains 82 discussion items: 19 KEEP, 38 REWORK, 18 OPTION, 3 OMIT and 4 HOLD. These are functional planning categories, not counts of OEM routines or commitments.

All recommendations below are provisional. An option may contain retained or redesigned components. An omission is not permission to disable legally required emissions equipment, a protective function, or a diagnostic on an operating vehicle.

## 2. Hardware platform and core operating system

| ID | OEM function | Proposal | Reason / work left to resolve |
|---|---|---|---|
| H01 | Reset, CPU initialization, chip selects, memory map, stack, reset causes | **KEEP** | Use proven processor configuration as the baseline. Qualify real RAM/EEPROM, external select wiring, reset cause handling and loader conditions separately. |
| H02 | Watchdog, clock monitor, illegal instruction and unexpected interrupt handling | **KEEP** | Preserve the purpose and verified hardware contract. Define recoverable versus terminal faults, output inhibition, recovery and restart criteria. |
| H03 | Board register initialization, periodic register refresh, heartbeat, shared port/latch publication | **REWORK** | Establish a safe board initialization and single owner for each shared register. Identify why refresh/heartbeat are required before changing cadence; actual default output levels remain unknown. |
| H04 | REF interrupt, reference timer and compare arming, RPM/period producers | **REWORK** | Keep the qualified reference-edge and timer hardware interfaces. Separate capture from engine calculations; derive the timing representation, event age and lost-reference behavior. |
| H05 | OC3 periodic service, OC1 knock observation, OC4/5 output timers, other captures/compare/overflow, XIRQ and fallback vectors | **KEEP** | Preserve the actual interrupt/vector and timer contracts for each admitted feature. Allocate channels and priorities according to new workload and physical uses; keep unknown or unused sources unavailable until qualified. |
| H06 | Fast service, sixteen-slot background scheduler, foreground wait, shared interrupt masking and state publication | **REWORK** | Keep bounded priorities and ownership, but schedule jobs by physical timing needs, not fixed OEM slot numbers. Define deadlines, execution budgets, overrun response and shared-state atomicity. |
| H07 | Old slot wrappers, redundant jump/return stubs, inert delay-return leaves | **OMIT** | Do not reproduce obsolete orchestration simply to keep its form. Check call/return, timing/delay and every job served by old wrappers before removal. |
| H08 | Working RAM initialization, controller seeds, boot acquisition and retained-state validation | **REWORK** | Initialize only owned data and validate versioned retained records. Establish which initial states are critical to fuel, spark, idle, transmission and diagnostics; handle untrusted or absent persistent data. |
| H09 | Factory arithmetic, lag/filter, rounded/saturated multiply, gain, lookup and interpolation primitives | **KEEP** | Reuse behaviorally verified and efficient primitives where they meet precision requirements. Evaluate alternative widths, rounding and interpolation per new physical model; do not preserve unnecessary truncation for its own sake. |
| H10 | OEM table/header/checksum conventions, image validity, flash/EPROM loader and calibration storage | **HOLD** | No OEM table layout requirement for the new design. Preserve required loader/image-integrity contracts until proven; separately specify new calibration format, versioning, checksum and rollback. Existing simulation BIN is not a programmable release. |

## 3. Sensors, signal processing and vehicle inputs

| ID | OEM function | Proposal | Reason / work left to resolve |
|---|---|---|---|
| S01 | Primary/auxiliary ADC acquisition, channel multiplexing, settling, timeouts, port inputs | **KEEP** | Preserve source-proven driver transactions where electrically qualified. Allocate acquisition cadence and channel ownership; verify settling, reference voltage, failure detection and sample coherence. |
| S02 | Throttle position (TPS), closed-throttle/zero learning, normalization, throttle transient | **REWORK** | Use calibrated minimum/maximum and plausibility; define learning conditions, deadband, rate of change and fault fallback without hiding actual throttle movement. |
| S03 | MAP, barometric pressure, MAP transient and environmental corrections | **REWORK** | Provide coherent absolute pressure, barometric estimate or separate sensor, filtering and transient metrics. Preserve actual hardware support; avoid claiming an unmeasured sensor or invalid pressure estimate. |
| S04 | Coolant and intake/manifold air temperature, charge temperature estimation | **REWORK** | Derive temperature conversion and filtering from sensor curves, accuracy and thermal dynamics. Share a valid temperature state with fuel, spark, idle, warm-up and applicable emissions controllers. |
| S05 | Battery voltage, electrical supply compensation and input fault handling | **REWORK** | Calibrate engineering-unit voltage and age; keep supply protection and diagnostics. Share with injector opening time, ignition/output behavior and any transmission current controller. |
| S06 | Engine speed, reference period, speed validity and absence detection | **REWORK** | Provide RPM/timebase with explicit pulsation filtering, resolution, engine geometry and timeout. Determine compatible reference patterns/cylinder configurations rather than assuming arbitrary ignition hardware. |
| S07 | Vehicle speed (VSS), speed filtering, output/turbine capture, speed ratios | **REWORK** | Retain speed validity and cadence, improve spike/noise rejection, and expose measured versus inferred speed/gear. Maintain dependent fuel cut, idle, cruise/governor, transmission and diagnostics. |
| S08 | Narrowband oxygen acquisition, activity/thresholds and feedback sensor validity | **REWORK** | Retain stock narrowband option and investigate wideband lambda input as a separate calibrated mode if supported. Define sensor warm-up, response delay, accuracy and failure fallback before fuel corrections. |
| S09 | Knock sensor and sample timing, analog conditioning and confidence | **KEEP** | Preserve qualified sensing/knock timing behavior; characterization required before deciding alternative knock estimation. No assumption that one engine's knock thresholds transfer to another. |
| S10 | Brake, range/park-neutral, A/C request, switch inputs and switch debouncing | **REWORK** | Publish debounced, valid/unknown states. Brake and transmission-related qualification remain mandatory whenever their outputs are used. Support different installations with explicit input allocation. |
| S11 | Extra sensor capability, frequency/MAF, optional auxiliary measurements | **OPTION** | Investigate available input channels and signal/timer limits. Do not invent hardware support for MAF, added pressure sensing or wideband inputs. Record acquisition, calibration and failover requirements before admission. |

## 4. Fuel delivery and air-charge model

| ID | OEM function | Proposal | Reason / work left to resolve |
|---|---|---|---|
| F01 | Fuel request qualification, cranking/running/stall state and fuel authorization | **REWORK** | Preserve fuel authorization and lost-reference cut behavior; make the engine-state machine explicit. Define transitions, cranking thresholds, restart and safety-inhibit relationships. |
| F02 | Fuel pump enable/feedback and priming | **KEEP** | Preserve the qualified protective relationship to ignition/reference validity and pump feedback. Specify any configurable prime strategy without sacrificing shutdown or electrical fault behavior. |
| F03 | VE selection, density, charge temperature, air charge/base pulse (IFR-style OEM calculation) | **REWORK** | Derive a physically consistent air-mass/fuel-mass model. Evaluate BPC and IFR methods, speed-density and optional MAF-derived load against calibrated actual fuel delivery. Allow alternate computation methods only where equivalent or measurably better. |
| F04 | Injector characterization, injector offset, battery and operating-voltage corrections | **REWORK** | Separate injector flow, dead time and minimum controllable delivery. Study characterization data and actual hardware limits; distinguish commanded pulse from delivered fuel. |
| F05 | Desired AFR/lambda, idle and environmental bias, power enrichment | **REWORK** | Use explicit commanded mixture targets, physically meaningful input coordinates, calibrated fuel properties and clear mode priority. Evaluate table sizes and interpolation after the error budget is known. |
| F06 | Crank-event gain, bank qualification, cranking fuel, startup seed and warm-up/afterstart decay | **REWORK** | Specify prime/cranking versus running delivery, temperature/elapsed-event dependence, bank and event geometry, and transitions. Avoid unnecessary special-case tables where a better model is justified. |
| F07 | TPS/MAP acceleration enrichment, transient gain, retained fuel reservoir and decay | **REWORK** | Investigate unified transient fuel estimation using pressure/throttle dynamics and wall-wetting/fuel-film behavior. No chosen model yet; preserve response and state continuity during tip-in, lift-off and restart. |
| F08 | Decel history, DFCO, temporary enleanment, fuel cut gates and post-corrections | **REWORK** | Define transparent cut/re-entry conditions, hysteresis, delay and priority. Prevent rapid mode oscillation and unintended fuel cut while torque is required; recover gracefully when reference/speed is uncertain. |
| F09 | Sync/async routing, packet accumulation, pulse finalization, bank/cadence and OEM scheduler tails | **REWORK** | Retain necessary ASIC delivery capabilities; reconsider mode transition criteria, minimum shot thresholds, fractional accumulation and command timing. Evaluate delivery against pulse uniformity and time deadlines rather than matching one OEM threshold. |
| F10 | Injector pulse and asynchronous packet publication, shared ASIC control and alternate output timer paths | **KEEP** | Preserve proven command frequency, duty, mode/cadence and ordered hardware writes. Keep the output driver independent of the fuel calculation; validate physical pulse behavior before authorizing any actuator. |
| F11 | Narrowband closed-loop proportional/integral correction, activity, mode qualification, fault gate | **REWORK** | Compare factory switch-based regulation with time-qualified feedback and wideband error-based control where available. Establish delay, correction limits, anti-windup, low-flow/misfire handling and open-loop neutrality. |
| F12 | BLM selection/transition, learned trim cells, limits, reset and boot clamp | **REWORK** | Retain learning capability but reconsider cell topology, learning rate, conditions, interpolation, persistence and separation from short-term corrections. Derive accuracy from actual mixture history; distinguish calibration updates from temporary trim. |
| F13 | EGR/purge compensation in fuel and BLM selection | **OPTION** | If supported emissions equipment changes cylinder charge, retain the corresponding model inputs and diagnostic dependencies. If absent in an approved configuration, define explicit neutral contributors instead of leaving stale corrections. |
| F14 | Fuel/RPM/vehicle-speed governor admission, targets, anticipation and actuation | **REWORK** | Separate mandatory engine protection from optional vehicle/industrial speed governing. Define limiter priorities, hysteresis and safe actuator interface; do not let removing optional governing remove RPM protection. |

## 5. Ignition, spark timing and knock

| ID | OEM function | Proposal | Reason / work left to resolve |
|---|---|---|---|
| K01 | Startup/ignition qualification, first reference coordinates, bypass/EST authority, missing-reference trap | **KEEP** | Preserve verified ignition hardware ownership and fault behavior. Define the transition between module-controlled and PCM-controlled timing, physical base reference and restart. No live timing command before qualification. |
| K02 | Spark load and base advance surface | **REWORK** | Select physical load coordinates and represent the timing target with adequate resolution. Reference factory calibration and measured engine response rather than assuming fixed grid dimensions. |
| K03 | Coolant, MAT, altitude/BARO, EGR/environmental and power-enrichment/low-octane modifiers | **REWORK** | Separate true physical corrections from legacy empirical offsets; evaluate importance, interaction and ordering. Keep applicable EGR compensation conditional on equipment. |
| K04 | Startup decay, idle spark, transient/acceleration and deceleration correction | **REWORK** | Specify spark as a torque/stability actuator across crank, idle, launch and transient conditions. Bound changes and avoid fighting the idle/fuel controllers. |
| K05 | Knock event observation, burst retard, normal retard, decay and low-octane learning | **REWORK** | Preserve protective knock response and qualified sensor interface. Explore event qualification and adaptive recovery; justify changes with independent data, noise rejection and explicit protective limits. |
| K06 | Transmission spark request and shift retard | **OPTION** | Maintain a bounded torque-reduction request interface for automatic transmissions and other approved torque consumers. Define arbitration and explicit neutral request when not configured. |
| K07 | Spark summation, service overrides, upper/lower advance limits and conversion/rounding | **REWORK** | Establish priority of protective limits versus requested timing, base timing and engineering-unit precision. Compare factory timing commands and application-specific response; restrict service overrides. |
| K08 | Spark rolling state, dwell/work period, ordered ASIC handoff and alternate RPM/shared exits | **KEEP** | Preserve physical protocol and reference-relative timing semantics, pending electrical/dwell validation. Keep calculation/control independent of the actuator driver. |
| K09 | Alternate ignition configurations/engine event geometry | **HOLD** | Investigate distributor/ignition-module patterns and achievable cylinder counts/methods. No arbitrary coil/trigger allocation assumed on existing hardware. |

## 6. Idle air and engine torque coordination

| ID | OEM function | Proposal | Reason / work left to resolve |
|---|---|---|---|
| I01 | IAC step sequencer, step limits, movement/enable, motor direction, shared output bits | **KEEP** | Retain qualified stepper-driver behavior; determine actual position/reset and polarity from board and actuator evidence. No driver authority from an untested logical position. |
| I02 | IAC boot/park/homing, retained learned cells, position seed, reset/switch/ring behavior | **REWORK** | Make position validity and homing explicit; investigate whether simpler initialization preserves restart and stall recovery. Protect shared switch and latch dependencies. |
| I03 | Desired idle RPM/airflow, crank/cold start/temperature targets | **REWORK** | Use clear airflow and speed objectives for cold/warm operation; derive needed calibration resolution and startup-to-idle transition. |
| I04 | Proportional, integral, derivative and error terms; composite position and conversion | **REWORK** | Evaluate suitable idle feedback structure, update rate, anti-windup and deadband, including coordination between air, spark and fuel corrections. Avoid assuming OEM gains or a specific final controller architecture. |
| I05 | Throttle follower, cracker, deceleration, transition decay/transfer and near-idle qualification | **REWORK** | Define off-idle airflow and return-to-idle behavior for takeoff, clutch disengagement, stopping and stall avoidance. Eliminate contradictory qualifiers only after their dependencies are understood. |
| I06 | Gear/park-drive, A/C accessory load, switch/kicker and torque compensation | **OPTION** | Support manual/automatic and equipped accessories through explicit load/torque requests. Investigate clutch/load detection independent of inappropriate forced Drive assumptions. |
| I07 | Slow adaptation, integral learning, service movement/overrides and IAC diagnostics | **REWORK** | Retain useful adaptation and troubleshooting; determine persistent versus transient state, control limits, safe service ownership, and failure recovery. |

## 7. Transmission and vehicle control

The proposed architecture is engine-capable without depending on a particular transmission, and transmission-capable when the configured hardware supports it. Manual mode is a first-class profile, not a globally forced OEM Drive bit. Automatic support is intentionally kept on the roadmap; no transmission module is proposed for wholesale deletion.

| ID | OEM function | Proposal | Reason / work left to resolve |
|---|---|---|---|
| T01 | Range/switch pattern, throttle and temperature inputs, capture, RPM/output speeds and slip | **OPTION** | Preserve automatic input qualification; make an interface for manual/nonelectronic applications. Supply valid shared range/load/speed states or explicit unavailable status to fuel, spark, idle and diagnostics. |
| T02 | Gear selection, gear/range priority, threshold descriptors, normal/kickdown and cold/fault behavior | **OPTION** | Retain a configurable automatic shift-strategy capability. Revisit shift surfaces and priorities rather than adopting OEM descriptor layout; preserve fail/fallback behavior. |
| T03 | Shift observation, movement, ratio estimation/classification, shift duration and long-shift monitoring | **OPTION** | Retain feedback needed to verify transmission response. Define event and speed validity, allowable shifts and timing; investigate explicit manual gear inference independently. |
| T04 | Line pressure, temperature/BARO/throttle factors, pressure floors and engagement/shift shaping | **OPTION** | Preserve required pressure control and protective limits; redesign pressure targets and transient modifiers once pressure/current hardware and measurement are characterized. |
| T05 | Fast force-current feedback and current reference/driver command | **KEEP** | Required for an admitted electronically controlled transmission. Preserve source/actuator interface and closed-loop protection; determine current scaling and deadlines before modifying the controller. |
| T06 | Shift/pressure adaptive cells, learning reasons/classification, retained checksum | **OPTION** | Retain adaptive capability for supported transmissions. Define eligibility, bounded adjustments, reset/versioning and measurable benefit versus factory. |
| T07 | Electronic TCC qualification, slip target, apply/release ramps, throttle events and timers | **OPTION** | Preserve controlled lockup/release and brake/fault/gear qualifications; evaluate a coherent target/slip model and response boundaries. |
| T08 | Nonelectronic TCC and shared output path | **OPTION** | Treat as a separate equipment profile. Preserve brake and safety release; qualify its shared output owner without assuming equivalence to electronic TCC. |
| T09 | Shift-solenoid requests and shared actuator publication | **KEEP** | Preserve electrically qualified output protocol and protection within admitted automatic configurations. Require one authoritative owner per output and explicit fail-state behavior. |
| T10 | Transmission torque/spark reduction, coolant/range/shift modifiers | **OPTION** | Retain a torque coordination interface; determine whether a better request model serves shifts without destabilizing engine control. Keep a neutral value when not applicable. |
| T11 | Shift lamp, gear indication, manual gear behavior and vehicle speed governing | **OPTION** | Provide appropriate driver information per application. Keep protective speed/RPM rules separate from optional lamps or vehicle-governor functionality. |
| T12 | Transmission-specific fault detection, reaction and service | **KEEP** | Retain qualified failure detection, safe reactions and troubleshooting whenever that transmission capability is admitted; no unqualified automatic output in manual profile. |

## 8. Emissions and auxiliary vehicle functions

Application configuration must reflect the actual equipment and applicable requirements. This proposal is not a road-use emissions exemption or a direction to defeat existing controls or monitors.

| ID | OEM function | Proposal | Reason / work left to resolve |
|---|---|---|---|
| E01 | EGR demand, valve position feedback, closed-reference learning and flow fraction | **OPTION** | Keep a configurable EGR capability with necessary fuel/spark compensation and diagnostics. If present/required, preserve functional performance; evaluate a clearer position/flow-control model. |
| E02 | Canister purge qualification, duty/adaptive control and fuel-vapor effects | **OPTION** | Keep configured evaporative control and mixture coordination. Review vapor contribution estimation and purge admission; do not assume unused equipment or ignore its required monitoring. |
| E03 | AIR injection, shared-output stages, catalyst estimate and related protection | **OPTION** | Preserve functionality and protection for applicable installations. Determine relevance and physical outputs by configuration; distinguish calculation of catalyst thermal state from any actual actuator. |
| E04 | Manifold tuning, A/C input/request and auxiliary/lamp outputs | **OPTION** | Allocate each supported feature to an explicit equipment profile and shared I/O owner. Define load compensation, signal polarity, arbitration and defaults. |
| E05 | Equipment-specific fault monitors and emissions-related feedback/trim dependencies | **KEEP** | Retain applicable diagnostic/feedback behavior whenever a function is equipped or required. Configuration-dependent neutral values and fault semantics must be explicit; no broad diagnostic suppression. |

## 9. Diagnostics, persistence, service and communications

| ID | OEM function | Proposal | Reason / work left to resolve |
|---|---|---|---|
| D01 | Engine sensor, mixture, speed, supply, ignition/EST and feedback fault monitors | **KEEP** | Preserve needed monitoring and protective response. Revisit thresholds/admission with the redesigned input/engine models. Distinguish current fault, retained history and warning criteria. |
| D02 | Transmission range, brake, temperature, current, speed-ratio/slip, solenoid, TCC and shift diagnostics | **KEEP** | Retain relevant safety diagnostics with the configured transmission. Include signal validity and a documented safe response rather than merely logging codes. |
| D03 | EGR/emissions fault monitors, closed-loop faults and actuator-feedback tests | **KEEP** | Preserve applicable monitoring and safe fault reaction; map to actual equipment and validated new model. Do not disable a monitor merely because its old algorithm is replaced. |
| D04 | Fault reaction masks, override gates, degraded operation and recovery | **REWORK** | Centralize fault qualification, reaction arbitration, degraded modes, recovery/latching and output inhibition. Maintain protective functionality while removing incidental coupling to legacy state bits. |
| D05 | OEM diagnostic codes, lamp/flash reporting, aging, clearing, retention and checksums | **REWORK** | Define readable diagnostic records with current/history status and source. Retain useful legacy code interpretation/compatibility; keep controlled clearing and storage integrity. Reserved codes remain reserved; no fabricated monitors. |
| D06 | Legitimate OEM service queries, local service overrides, status and cleanup | **REWORK** | Retain useful diagnostics and bounded service controls. Explicit authorization, operating gates and cleanup/timeouts determine what is allowed; no uncontrolled output access. |
| D07 | Factory manufacturing-test dispatch, output cycling and test-only modes | **OMIT** | Exclude the obsolete production-test mechanism from normal runtime. Identify any genuinely required factory admission or hardware qualification tasks and design separate controlled bench/service checks, with test loads isolated and outputs inhibited outside tests. |
| D08 | Arbitrary factory RAM-code upload/callback, raw unrestricted execution | **OMIT** | No unrestricted executable upload path in the new runtime. Preserve evidence of its OEM behavior. Design any future programming/calibration or diagnostic protocol around authorized addresses and verified image validity rather than arbitrary code execution. |
| D09 | External extension hooks and optional supplied-code connection/signature probe | **HOLD** | The eight fixed external call sites and dynamic callback are unqualified. Proposed initial module-absent configuration; do not invoke, assume successful no-ops, or emulate unknown supplied bodies. Define supported extension interface only if justified. |
| D10 | Retained configuration, learned fuel/idle/transmission state, diagnostic log and boot validity | **REWORK** | Establish per-feature persistence, validity/versioning and bounded writes. Define defaults, safe recovery from invalid records, and migration. Do not tie adaptive-state layout to calibration data or assume EEPROM backing/writability. |
| C01 | SCI baud/framing, receive/transmit state, queue/interrupt admission and checksums | **KEEP** | Preserve source-proven serial wire behavior and qualified hardware driver for legacy compatibility; evaluate buffering/CPU cost. No transport assumptions across other PCM platforms. |
| C02 | ALDL stock packet readout, service IDs, data field definitions and diagnostics | **OPTION** | Retain a compatible, read/diagnostic subset where feasible, with clear distinction between original and custom data layouts. Review tooling and compatibility before dropping any needed service. |
| C03 | Custom telemetry, calibration access, logging, live tuning and definition generation | **REWORK** | Design a clear, versioned interface for engineering values, command mirrors, event age and validity. Generate definitions from the actual built image and scaling. Keep write permissions and fault/fallback controls explicit. |
| C04 | Firmware update/programming and image integrity, calibration transfer/rollback | **HOLD** | Determine actual loader, memory technology, checksums and recovery from interruption. No flash operation is authorized by this proposal or the simulation BIN. |

## 10. Proposed disposition in plain language

| Retain as the foundation | Revisit deliberately | Keep equipment-specific | Leave behind only after gap review |
|---|---|---|---|
| Processor startup, interrupt/vector semantics, hardware driver protocols, timing, protection and diagnostics | Air charge/fueling, spark model, idle control, sensor scaling, adaptation, scheduler, arbitration, diagnostics records, calibration representation | Manual/automatic configurations, output types, transmission features, accessory/emissions controls, compatible legacy interfaces and optional additional sensors | OEM scheduling wrappers and obsolete inert stubs, unrestricted factory executable upload, manufacturing-test mechanism in ordinary runtime |

The original 7427 is not an undesirable feature list to prune blindly: each removed mechanism may supply state and timing to systems we mean to retain. We propose abandoning unsupported legacy **implementations**, not silently abandoning their essential functions.

## 11. Gap register — agenda for the next brainstorming review

Do not select final algorithms at this meeting. First review the above dispositions, then use the following question list to design substitutes and resolve dependencies.

| Gap | Why this matters | Discussion needed before final design |
|---|---|---|
| G01 Hardware and timing limits | CPU and ASIC protocols are fixed, physical behavior is not fully verified. | Board I/O, chip-select and clock identification; sensor ranges, capture/driver capabilities, safe defaults, output command deadlines, watchdog and loader. |
| G02 Engine and operating-state abstractions | OEM crank/run/reference logic owns more than fuel mode. | Configurable engine/event geometry, reference validity, ignition ownership, start/stall/restart, manual/automatic admission, coherent time stamps and state age. |
| G03 Sensor/data model | Legacy consumers share converted values, flags and filters. | Common physical units, ranges, filtering, fault confidence, stale-data rules and calibration parameters; optional input capabilities supported by actual hardware. |
| G04 Fuel and spark physical objectives | Different algorithms and calibrations may legitimately give different outputs. | Candidate air-charge/fuel-mass and ignition/torque models; operating domain, injectors, fuel properties, precision, physical measurement and timing. |
| G05 Transient and feedback behavior | Removing BLM, AE, idle or timing terms without understanding their role can leave holes. | Choose functional replacements for transient fueling, idle/torque coordination, fuel feedback and learning, recovery and protection. |
| G06 Scheduler and communication ownership | Removing OEM slot structure may remove periodic producers or change latency. | Rate-group versus event-driven execution, CPU budget, interrupt priorities, ordering, atomic publication, worst-case load and logging bandwidth. |
| G07 Optional equipment and transmission | Manual/no-equipment configurations must not leave uninitialized shared state or invalid commands. | Capability matrix, neutral/invalid signal semantics, output ownership, conditional diagnostics, mandatory controls and cross-system torque/load requests. |
| G08 Retained state, service and diagnostics | Old routines seed histories, validate stored data and clear service state. | Versioned persistent records, initialization, fault lifecycle, bounded service/override and programming capability, rollback and recovery. |
| G09 Calibration and data representation | OEM addresses and tables are incidental except for genuine hardware constraints. | Per-system model units/range/error, numerical bit widths/rounding, table breakpoints, interpolation, measured resource/cycle cost and definition generation. |
| G10 Evidence and evaluation | A few passing factory cases do not establish a superior controller. | Select measured factory/reference cases, independent physical data and uncertainty, tolerance/latency criteria, regression scenarios, and acceptance evidence per subsystem. |

## 12. Future program of work

| Review | Output | Approval gate |
|---|---|---|
| **A — Preliminary proposal (this document)** | OEM functional inventory and recommendations | Agree on each proposal, including HOLD items and application scope. Amend decisions; no implementation authority yet. |
| **B — Creative engineering review** | Alternative solutions for every gap and redesign, based on physical objectives and known hardware | Select feasible concepts; identify any bench evidence or unresolved hardware limits. Do not settle on a model solely because it resembles GM's. |
| **C — Final architecture and specification review** | Per-feature interface, calibration/data and numerical spec, resource/deadline allowances, operating modes, safety/fault behavior and acceptance criteria | Verify no forgotten producers, consumers, functions, shared outputs or equipment requirements; close or explicitly defer every minor decision. Freeze approved initial revision. |
| **D — Implement foundation extensions** | Hardware-qualified acquisition, timebase and state infrastructure | Demonstrate exact or intentionally improved behavior, confirmed ownership and safe bench operation. |
| **E — Implement approved systems in dependency order** | Isolated, measurable fuel, ignition, idle, optional transmission/auxiliary and diagnostic modules | Compare every change to the factory baseline and independent model/measurement; meet workload/deadline and resource constraints. Keep actuators unavailable until qualified. |
| **F — Integrated controller review** | Persistent cross-system scenarios, fault recovery and qualified operation; calibration/definition output and versioned release records | Demonstrate integrated accuracy and timing, hardware behavior, relevant legal/operating requirements and rollback. No production or vehicle authorization by a source-only test. |

### Board decisions to record

- Is initial scope a general configurable native 7427 controller, with a manual-engine configuration as an early development profile and automatic capabilities retained for subsequent admission?
- Agree to KEEP/REWORK/OPTION/OMIT/HOLD recommendations by ID or revise them.
- Which application-specific capabilities should be in the first approved implementation versus later revisions?
- Are the proposed omissions limited to obsolete mechanisms, with every necessary function replaced or explicitly out of scope?
- What physical measurement/evidence is needed for the first three highest-priority gaps?

After this review, move to **B — Creative engineering review**. Do not skip directly to final table sizes, calibration formats, output commands, or implementation.

## Appendix: OEM coverage and source basis

The proposal is organized by engineering responsibilities rather than individual functions or instructions. We reviewed the known 15 OEM semantic subsystem families and the factory function/frontier inventories to check scope; the proposed categories are deliberately grouped for discussion, not a replacement for those inventories. Some inferred labels, optional hardware, external effects and exact physical behavior remain unknown.

| OEM inventory family | Roadmap section |
|---|---|
| Drivers, startup, interrupts, kernel, slots, system | H01–H10, S01, F10, K08, I01, D07–D10, C01–C04 |
| Math | H09 and numerical requirements for all redesigned systems |
| Sensors | S01–S11, T01 |
| Fuel | F01–F14 |
| Spark | K01–K09 |
| Idle | I01–I07 |
| Transmission | T01–T12; shared inputs and governor in S07 and F14 |
| Emissions | E01–E05 and F13, K03, T08 |
| Service | D01–D10 |
| Serial | C01–C04, D06–D09 |
| External execution frontiers | D08–D09 |

Reference material:

- [Factory entry inventory and status](../../../docs/audit/CURRENT_FUNCTIONAL_COMPLETENESS.md); [OEM subsystem inventory](../../../semantic-graph/INDEX.md); [external frontier inventory](../../../maps/audit/external_frontier_inventory.csv).
- [Hardware and external boundaries](../../../docs/analysis/FACTORY_EXTERNAL_HARDWARE_BOUNDARIES.md), [interrupt/timing](../../../docs/analysis/FACTORY_INTERRUPT_AND_TIMING_CLOSURE.md), [scheduler](../../../docs/analysis/FACTORY_SCHEDULER_MAP.md), [startup/reference/EST](../../../docs/analysis/FACTORY_STARTUP_REF_EST_LIFECYCLE.md).
- [OEM fuel calculations](../../../docs/analysis/FACTORY_UPSTREAM_FUEL_CALCULATIONS.md), [fuel command handoff](../../../docs/analysis/FACTORY_FUEL_INTEGER_HANDOFF.md), [spark calculations](../../../docs/analysis/FACTORY_UPSTREAM_SPARK_CALCULATIONS.md), [idle controller](../../../docs/analysis/FACTORY_IAC_CONTROLLER.md).
- [Transmission](../../../docs/analysis/FACTORY_TRANSMISSION_CONTROL.md), [emissions](../../../docs/analysis/FACTORY_EMISSIONS_CONTROL.md), [diagnostics](../../../docs/analysis/FACTORY_DIAGNOSTICS.md), [serial/service](../../../docs/analysis/FACTORY_SERIAL_SERVICE_CLOSURE.md).
- [Repository engineering policy](../../../../AGENTS.md#factory-baseline-and-engineering-improvement-policy).

Stock reference: BMHM $31 image SHA-256 `6188975246cf0042979f3a1694e3d43a2985a1452e7547a3b9e8a66d10e65004`. No code, calibration or physical implementation changes are made by this proposal.
