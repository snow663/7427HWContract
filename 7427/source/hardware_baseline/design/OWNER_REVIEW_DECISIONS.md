# Owner decision register — completed preliminary review

This register supersedes the first-pass selections in the
[preliminary OEM system design proposal](OEM_SYSTEM_DESIGN_PROPOSAL.md) without
changing that original proposal or its recommendation history. It records
owner-selected and delegated designations exactly as returned in the
[submitted questionnaire export](7427_owner_decisions.json).

**Progress:** 82/82 designated (48 owner, 34 delegated); 0 pending.
The preliminary designation phase is complete. The next phase is the creative
engineering review: brainstorm alternatives and resolve dependencies before
finalizing a design specification.

| Designation | Count |
|---|---:|
| Keep | 18 |
| Omit | 17 |
| Omit and replace | 8 |
| Keep and modify | 36 |
| Swap from R6 | 3 |

**Import provenance:** target `GM 16197427 native 7427`; schema
`7427-oem-decisions-v1`; exported at `2026-12-30T00:47:41.735Z` (UTC).
SHA-256 of the unmodified submitted file:
`3a71ebedf2338bd9991d924097a595e82d566d12e534ce8af7b74e17d6c14dcf`.

- The two earlier explicit owner decisions (H01 and H06) are preserved.
- The owner changed two previously delegated choices: D02 from Keep to Omit,
  and D03 from Keep to Keep and modify. The other delegated choices remain
  marked Delegated, not relabeled as explicit owner decisions.
- Notes below are verbatim from the export; earlier expressions such as
  "remains open" refer to the historical delegation context, not to an
  unresolved designation today. A dash means no note was submitted.
- Keep means retain the function within an admitted configuration, not that
  the equipment must be installed or any code has been certified. Omit means
  a preliminary derivative-scope decision, not permission to remove required
  safeguards or applicable compliance functions. Omit and replace requires
  the functional gap to be designed. Swap from R6 is intent to use the
  owner's R6 implementation, not a claim that it has been located, ported,
  verified or admitted.
- These decisions apply only to the new native 7427 derivative. The independent
  factory reconstruction, original ROM, existing hardware baseline, 7060
  and hybrid workstreams remain unchanged. No algorithms, table sizes,
  calibration layouts, code changes, output activation or flashing are
  authorized by this record.

## Individual designations

| ID | Function | Designation | Chosen by | Submitted note |
|---|---|---|---|---|
| H01 | Reset, CPU initialization, chip selects, memory map, stack, reset causes | **Keep** | Owner | Owner explicitly chose Keep. |
| H02 | Watchdog, clock monitor, illegal instruction and unexpected interrupt handling | **Keep** | Delegated | Protective hardware behavior; delegated as obvious. |
| H03 | Board register initialization, periodic register refresh, heartbeat, shared port/latch publication | **Keep and modify** | Delegated | Keep hardware-required setup, refresh and publication; revisit ownership only. |
| H04 | REF interrupt, reference timer and compare arming, RPM/period producers | **Keep and modify** | Delegated | Keep hardware reference and compare interface; S06 remains open for RPM/period method. |
| H05 | OC3 periodic service, OC1 knock observation, OC4/5 output timers, other captures/compare/overflow, XIRQ and fallback vectors | **Keep** | Delegated | Keep qualified vector/channel contracts; enable only admitted equipment. |
| H06 | Fast service, sixteen-slot background scheduler, foreground wait, shared interrupt masking and state publication | **Omit and replace** | Owner | Owner explicitly chose Omit and replace; scheduler design to be reviewed later. |
| H07 | Old slot wrappers, redundant jump/return stubs, inert delay-return leaves | **Omit** | Delegated | Omit old wrappers and demonstrably redundant stubs only; required jobs and delays survive under H06. |
| H08 | Working RAM initialization, controller seeds, boot acquisition and retained-state validation | **Keep and modify** | Delegated | Initialization and owned state remain necessary; new layout and validation will be designed later. |
| H09 | Factory arithmetic, lag/filter, rounded/saturated multiply, gain, lookup and interpolation primitives | **Keep** | Delegated | Keep proven efficient primitives where appropriate; each future model can choose representation. |
| H10 | OEM table/header/checksum conventions, image validity, flash/EPROM loader and calibration storage | **Keep and modify** | Delegated | Preserve hardware-required validity/loader constraints; revise derivative format only after qualification. |
| S01 | Primary/auxiliary ADC acquisition, channel multiplexing, settling, timeouts, port inputs | **Keep** | Delegated | Preserve hardware acquisition transactions; signal processing decisions are separate. |
| S02 | Throttle position (TPS), closed-throttle/zero learning, normalization, throttle transient | **Keep and modify** | Owner | — |
| S03 | MAP, barometric pressure, MAP transient and environmental corrections | **Keep and modify** | Owner | — |
| S04 | Coolant and intake/manifold air temperature, charge temperature estimation | **Keep and modify** | Owner | — |
| S05 | Battery voltage, electrical supply compensation and input fault handling | **Keep and modify** | Delegated | Keep supply acquisition, compensation and protection; units/scaling to be specified. |
| S06 | Engine speed, reference period, speed validity and absence detection | **Keep and modify** | Owner | — |
| S07 | Vehicle speed (VSS), speed filtering, output/turbine capture, speed ratios | **Omit and replace** | Owner | — |
| S08 | Narrowband oxygen acquisition, activity/thresholds and feedback sensor validity | **Keep and modify** | Owner | — |
| S09 | Knock sensor and sample timing, analog conditioning and confidence | **Keep** | Delegated | Keep physical sensing and qualified sample timing; K05 remains open for knock strategy. |
| S10 | Brake, range/park-neutral, A/C request, switch inputs and switch debouncing | **Keep and modify** | Delegated | Keep necessary switch inputs and validity; profile ownership to be specified. |
| S11 | Extra sensor capability, frequency/MAF, optional auxiliary measurements | **Omit and replace** | Owner | — |
| F01 | Fuel request qualification, cranking/running/stall state and fuel authorization | **Keep and modify** | Delegated | Keep operating-state qualification and protective fuel authorization; refine architecture later. |
| F02 | Fuel pump enable/feedback and priming | **Keep** | Delegated | Keep protective pump enable/shutdown and feedback; details later. |
| F03 | VE selection, density, charge temperature, air charge/base pulse (IFR-style OEM calculation) | **Omit and replace** | Owner | — |
| F04 | Injector characterization, injector offset, battery and operating-voltage corrections | **Keep and modify** | Owner | — |
| F05 | Desired AFR/lambda, idle and environmental bias, power enrichment | **Keep and modify** | Owner | — |
| F06 | Crank-event gain, bank qualification, cranking fuel, startup seed and warm-up/afterstart decay | **Keep and modify** | Owner | — |
| F07 | TPS/MAP acceleration enrichment, transient gain, retained fuel reservoir and decay | **Omit and replace** | Owner | — |
| F08 | Decel history, DFCO, temporary enleanment, fuel cut gates and post-corrections | **Keep and modify** | Owner | — |
| F09 | Sync/async routing, packet accumulation, pulse finalization, bank/cadence and OEM scheduler tails | **Keep and modify** | Owner | — |
| F10 | Injector pulse and asynchronous packet publication, shared ASIC control and alternate output timer paths | **Keep** | Delegated | Keep ASIC command protocol, independently of new fuel calculation. |
| F11 | Narrowband closed-loop proportional/integral correction, activity, mode qualification, fault gate | **Keep and modify** | Owner | — |
| F12 | BLM selection/transition, learned trim cells, limits, reset and boot clamp | **Omit and replace** | Owner | — |
| F13 | EGR/purge compensation in fuel and BLM selection | **Omit** | Owner | — |
| F14 | Fuel/RPM/vehicle-speed governor admission, targets, anticipation and actuation | **Omit** | Owner | — |
| K01 | Startup/ignition qualification, first reference coordinates, bypass/EST authority, missing-reference trap | **Keep** | Delegated | Keep proven startup/reference/EST protection. |
| K02 | Spark load and base advance surface | **Keep and modify** | Owner | — |
| K03 | Coolant, MAT, altitude/BARO, EGR/environmental and power-enrichment/low-octane modifiers | **Keep and modify** | Owner | — |
| K04 | Startup decay, idle spark, transient/acceleration and deceleration correction | **Keep and modify** | Owner | — |
| K05 | Knock event observation, burst retard, normal retard, decay and low-octane learning | **Keep and modify** | Owner | — |
| K06 | Transmission spark request and shift retard | **Omit** | Owner | — |
| K07 | Spark summation, service overrides, upper/lower advance limits and conversion/rounding | **Keep and modify** | Owner | — |
| K08 | Spark rolling state, dwell/work period, ordered ASIC handoff and alternate RPM/shared exits | **Keep** | Delegated | Keep physical spark command protocol independently of model design. |
| K09 | Alternate ignition configurations/engine event geometry | **Keep and modify** | Owner | — |
| I01 | IAC step sequencer, step limits, movement/enable, motor direction, shared output bits | **Keep** | Delegated | Keep qualified IAC driver/step limits. |
| I02 | IAC boot/park/homing, retained learned cells, position seed, reset/switch/ring behavior | **Keep and modify** | Delegated | Keep position validity/homing/reset; revisit initialization representation, not physical assumptions. |
| I03 | Desired idle RPM/airflow, crank/cold start/temperature targets | **Swap from R6** | Owner | — |
| I04 | Proportional, integral, derivative and error terms; composite position and conversion | **Swap from R6** | Owner | — |
| I05 | Throttle follower, cracker, deceleration, transition decay/transfer and near-idle qualification | **Swap from R6** | Owner | — |
| I06 | Gear/park-drive, A/C accessory load, switch/kicker and torque compensation | **Omit and replace** | Owner | — |
| I07 | Slow adaptation, integral learning, service movement/overrides and IAC diagnostics | **Keep and modify** | Owner | — |
| T01 | Range/switch pattern, throttle and temperature inputs, capture, RPM/output speeds and slip | **Keep and modify** | Delegated | Keep input qualification for admitted transmission profiles; shared interface to be specified. |
| T02 | Gear selection, gear/range priority, threshold descriptors, normal/kickdown and cold/fault behavior | **Omit** | Owner | — |
| T03 | Shift observation, movement, ratio estimation/classification, shift duration and long-shift monitoring | **Keep and modify** | Delegated | Keep shift observation and feedback for admitted automatic profiles; redesign representation as needed. |
| T04 | Line pressure, temperature/BARO/throttle factors, pressure floors and engagement/shift shaping | **Omit** | Owner | — |
| T05 | Fast force-current feedback and current reference/driver command | **Keep** | Delegated | Keep current-driver/protection contract if electronic automatic control is admitted. |
| T06 | Shift/pressure adaptive cells, learning reasons/classification, retained checksum | **Omit** | Owner | — |
| T07 | Electronic TCC qualification, slip target, apply/release ramps, throttle events and timers | **Omit** | Owner | — |
| T08 | Nonelectronic TCC and shared output path | **Omit** | Owner | — |
| T09 | Shift-solenoid requests and shared actuator publication | **Keep** | Delegated | Keep qualified driver/output contract if equipment is admitted. |
| T10 | Transmission torque/spark reduction, coolant/range/shift modifiers | **Omit** | Owner | — |
| T11 | Shift lamp, gear indication, manual gear behavior and vehicle speed governing | **Omit** | Owner | — |
| T12 | Transmission-specific fault detection, reaction and service | **Keep** | Delegated | Keep applicable transmission fault detection and response. |
| E01 | EGR demand, valve position feedback, closed-reference learning and flow fraction | **Omit** | Owner | — |
| E02 | Canister purge qualification, duty/adaptive control and fuel-vapor effects | **Omit** | Owner | — |
| E03 | AIR injection, shared-output stages, catalyst estimate and related protection | **Omit** | Owner | — |
| E04 | Manifold tuning, A/C input/request and auxiliary/lamp outputs | **Keep and modify** | Owner | — |
| E05 | Equipment-specific fault monitors and emissions-related feedback/trim dependencies | **Keep** | Delegated | Keep applicable equipment monitoring and feedback dependencies. |
| D01 | Engine sensor, mixture, speed, supply, ignition/EST and feedback fault monitors | **Keep** | Delegated | Keep protective engine monitoring. |
| D02 | Transmission range, brake, temperature, current, speed-ratio/slip, solenoid, TCC and shift diagnostics | **Omit** | Owner | — |
| D03 | EGR/emissions fault monitors, closed-loop faults and actuator-feedback tests | **Keep and modify** | Owner | — |
| D04 | Fault reaction masks, override gates, degraded operation and recovery | **Keep and modify** | Delegated | Retain protective response and recovery; reorganize arbitration later. |
| D05 | OEM diagnostic codes, lamp/flash reporting, aging, clearing, retention and checksums | **Keep and modify** | Delegated | Keep diagnostics and integrity; adapt representation and reporting later. |
| D06 | Legitimate OEM service queries, local service overrides, status and cleanup | **Keep and modify** | Delegated | Keep legitimate service and cleanup; redesign bounded authorization/ownership later. |
| D07 | Factory manufacturing-test dispatch, output cycling and test-only modes | **Omit and replace** | Delegated | Replace manufacturing-test mechanism with a separately qualified, bounded bench/service facility. |
| D08 | Arbitrary factory RAM-code upload/callback, raw unrestricted execution | **Omit** | Delegated | Omit unrestricted runtime RAM-code execution; legitimate update/calibration services are separate. |
| D09 | External extension hooks and optional supplied-code connection/signature probe | **Omit** | Owner | — |
| D10 | Retained configuration, learned fuel/idle/transmission state, diagnostic log and boot validity | **Keep and modify** | Delegated | Keep persisted-state validation; new versioned representation to be specified. |
| C01 | SCI baud/framing, receive/transmit state, queue/interrupt admission and checksums | **Keep** | Delegated | Keep qualified SCI transport; packet choices C02/C03 remain open. |
| C02 | ALDL stock packet readout, service IDs, data field definitions and diagnostics | **Keep** | Owner | — |
| C03 | Custom telemetry, calibration access, logging, live tuning and definition generation | **Keep and modify** | Owner | — |
| C04 | Firmware update/programming and image integrity, calibration transfer/rollback | **Keep and modify** | Delegated | Keep image integrity and recovery requirements; programming/loader capability unqualified. |

## Next review — creative engineering agenda

Suggested discussion order, not final design decisions. Each group includes
related dependencies so that a discarded OEM mechanism does not silently
discard a required physical function.

| Review topic | Decision IDs | Questions to resolve |
|---|---|---|
| Scheduler and hardware foundation | H03–H10, F10, K08, I01, C01 | H06 replaces the scheduler; H07 removes redundant wrappers. Inventory required jobs, rates, events, deadlines and interrupt ownership; establish resource and time budgets, coherent shared state and qualified hardware boundaries. |
| Input and state model | S02–S11, F01, T01, T03 | Replace VSS processing (S07) and additional sensor capability (S11); agree on engine/reference geometry, physical units, filtering, uncertainty, validity, optional sensors and gear/vehicle state. |
| Air charge and fuel delivery | F03–F10, F13, F14 | Replace the air-charge/base-fuel model and transient fueling; define injector characteristics, sync/async delivery and state transitions. Resolve compensation dependencies and the protective limits affected by the governor omission before any implementation. |
| Mixture feedback and learning | S08, F11, F12, D01, D04, D10 | Redesign feedback and replace long-term learning; discuss narrowband/wideband capability, transport delays, learning qualification, persistent state and fault handling. |
| Spark and knock | K02–K07, K09 | Discuss spark model, correction ownership, knock response, fault/limit arbitration, cylinder/event configuration and absence of transmission spark requests. |
| R6 idle subsystem | I02–I07 | Identify the precise R6 source, version and the three selected functions (I03–I05). Resolve interfaces, timebase, limits, state, accessory/gear-load replacement (I06), adaptation and service. |
| Transmission and equipment scope | T01–T12, E01–E05, F13, K06, D02–D04 | Distinguish manual/engine-only scope from any future automatic or equipment-support profile. Resolve retained drivers and monitors versus omitted control strategies; keep unadmitted outputs unavailable, and identify any required protection, compatibility and applicable compliance functions. |
| Diagnostics, service and telemetry | D01–D10, C01–C04 | Resolve revised diagnostics, the manufacturing-test replacement (D07), omitted unrestricted execution and extension hooks (D08–D09), retained ALDL compatibility, telemetry, recovery and configuration validity. |

All eight **Omit and replace** decisions are in this agenda: H06, S07, S11,
F03, F07, F12, I06 and D07. The three R6 substitutions are I03 (desired idle
speed and airflow), I04 (idle feedback controller) and I05 (throttle follower
and return to idle). R6 source identity and qualification are still open.

### Review boundaries

- In the preliminary design review, settle the intended implementation scope
  and replacement responsibilities (including F14, T05/T09/T12 versus omitted
  transmission functions, and E05/D03 versus omitted equipment control).
  These are interface and safety questions, not changes to the submitted
  choices. Keep the independent factory baseline complete.
- Before final approval, identify the exact factory, intended, ideal and
  measured reference models and the relevant calibration mapping, operating
  domain, tolerances, timing and CPU workload acceptance criteria.
- Conclude the creative engineering review with an agreed design proposal.
  Review all remaining interfaces, numerical representation and table
  size/accuracy specifications before authorizing implementation.
