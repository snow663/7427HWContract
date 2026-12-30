# Owner decision register — first review

This register records the requested five designations against the IDs in the
[preliminary OEM system design proposal](OEM_SYSTEM_DESIGN_PROPOSAL.md).
It is a working planning record, separate from the original proposal. The [HTML questionnaire](7427_decision_questionnaire.html) is the interactive review copy; export JSON to transfer completed decisions back into this register.
No table sizes, algorithms, calibration details or code changes are authorized
by a designation.

**Five designations:** Keep; Omit; Omit and replace (write a new function);
Keep and modify; Swap from R6. Pending is a review state, not a designation.

H01 was explicitly selected by the owner. The owner delegated straightforward
decisions; the entries marked **Delegated** are assistant proposals made under
that instruction and are reviewable or reversible. No R6 substitution has been
assumed. A Keep for equipment-specific protection or hardware drivers is
conditional on that supported feature being admitted in a configuration; it
does not force the equipment to be installed, waive legal requirements, or
authorize any live output. Electrical/loader qualification is unchanged.

**Progress:** 38 designated (2 owner, 36 delegated);
44 pending. The owner's next review item is S02. Subsequent answers will be
recorded by ID; detailed design follows only after the full designation pass.

| ID | Function | Designation | Chosen by | Boundary / note |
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
| S02 | Throttle position (TPS), closed-throttle/zero learning, normalization, throttle transient | **Pending** | Owner review | — |
| S03 | MAP, barometric pressure, MAP transient and environmental corrections | **Pending** | Owner review | — |
| S04 | Coolant and intake/manifold air temperature, charge temperature estimation | **Pending** | Owner review | — |
| S05 | Battery voltage, electrical supply compensation and input fault handling | **Keep and modify** | Delegated | Keep supply acquisition, compensation and protection; units/scaling to be specified. |
| S06 | Engine speed, reference period, speed validity and absence detection | **Pending** | Owner review | — |
| S07 | Vehicle speed (VSS), speed filtering, output/turbine capture, speed ratios | **Pending** | Owner review | — |
| S08 | Narrowband oxygen acquisition, activity/thresholds and feedback sensor validity | **Pending** | Owner review | — |
| S09 | Knock sensor and sample timing, analog conditioning and confidence | **Keep** | Delegated | Keep physical sensing and qualified sample timing; K05 remains open for knock strategy. |
| S10 | Brake, range/park-neutral, A/C request, switch inputs and switch debouncing | **Keep and modify** | Delegated | Keep necessary switch inputs and validity; profile ownership to be specified. |
| S11 | Extra sensor capability, frequency/MAF, optional auxiliary measurements | **Pending** | Owner review | — |
| F01 | Fuel request qualification, cranking/running/stall state and fuel authorization | **Keep and modify** | Delegated | Keep operating-state qualification and protective fuel authorization; refine architecture later. |
| F02 | Fuel pump enable/feedback and priming | **Keep** | Delegated | Keep protective pump enable/shutdown and feedback; details later. |
| F03 | VE selection, density, charge temperature, air charge/base pulse (IFR-style OEM calculation) | **Pending** | Owner review | — |
| F04 | Injector characterization, injector offset, battery and operating-voltage corrections | **Pending** | Owner review | — |
| F05 | Desired AFR/lambda, idle and environmental bias, power enrichment | **Pending** | Owner review | — |
| F06 | Crank-event gain, bank qualification, cranking fuel, startup seed and warm-up/afterstart decay | **Pending** | Owner review | — |
| F07 | TPS/MAP acceleration enrichment, transient gain, retained fuel reservoir and decay | **Pending** | Owner review | — |
| F08 | Decel history, DFCO, temporary enleanment, fuel cut gates and post-corrections | **Pending** | Owner review | — |
| F09 | Sync/async routing, packet accumulation, pulse finalization, bank/cadence and OEM scheduler tails | **Pending** | Owner review | — |
| F10 | Injector pulse and asynchronous packet publication, shared ASIC control and alternate output timer paths | **Keep** | Delegated | Keep ASIC command protocol, independently of new fuel calculation. |
| F11 | Narrowband closed-loop proportional/integral correction, activity, mode qualification, fault gate | **Pending** | Owner review | — |
| F12 | BLM selection/transition, learned trim cells, limits, reset and boot clamp | **Pending** | Owner review | — |
| F13 | EGR/purge compensation in fuel and BLM selection | **Pending** | Owner review | — |
| F14 | Fuel/RPM/vehicle-speed governor admission, targets, anticipation and actuation | **Pending** | Owner review | — |
| K01 | Startup/ignition qualification, first reference coordinates, bypass/EST authority, missing-reference trap | **Keep** | Delegated | Keep proven startup/reference/EST protection. |
| K02 | Spark load and base advance surface | **Pending** | Owner review | — |
| K03 | Coolant, MAT, altitude/BARO, EGR/environmental and power-enrichment/low-octane modifiers | **Pending** | Owner review | — |
| K04 | Startup decay, idle spark, transient/acceleration and deceleration correction | **Pending** | Owner review | — |
| K05 | Knock event observation, burst retard, normal retard, decay and low-octane learning | **Pending** | Owner review | — |
| K06 | Transmission spark request and shift retard | **Pending** | Owner review | — |
| K07 | Spark summation, service overrides, upper/lower advance limits and conversion/rounding | **Pending** | Owner review | — |
| K08 | Spark rolling state, dwell/work period, ordered ASIC handoff and alternate RPM/shared exits | **Keep** | Delegated | Keep physical spark command protocol independently of model design. |
| K09 | Alternate ignition configurations/engine event geometry | **Pending** | Owner review | — |
| I01 | IAC step sequencer, step limits, movement/enable, motor direction, shared output bits | **Keep** | Delegated | Keep qualified IAC driver/step limits. |
| I02 | IAC boot/park/homing, retained learned cells, position seed, reset/switch/ring behavior | **Keep and modify** | Delegated | Keep position validity/homing/reset; revisit initialization representation, not physical assumptions. |
| I03 | Desired idle RPM/airflow, crank/cold start/temperature targets | **Pending** | Owner review | — |
| I04 | Proportional, integral, derivative and error terms; composite position and conversion | **Pending** | Owner review | — |
| I05 | Throttle follower, cracker, deceleration, transition decay/transfer and near-idle qualification | **Pending** | Owner review | — |
| I06 | Gear/park-drive, A/C accessory load, switch/kicker and torque compensation | **Pending** | Owner review | — |
| I07 | Slow adaptation, integral learning, service movement/overrides and IAC diagnostics | **Pending** | Owner review | — |
| T01 | Range/switch pattern, throttle and temperature inputs, capture, RPM/output speeds and slip | **Keep and modify** | Delegated | Keep input qualification for admitted transmission profiles; shared interface to be specified. |
| T02 | Gear selection, gear/range priority, threshold descriptors, normal/kickdown and cold/fault behavior | **Pending** | Owner review | — |
| T03 | Shift observation, movement, ratio estimation/classification, shift duration and long-shift monitoring | **Keep and modify** | Delegated | Keep shift observation and feedback for admitted automatic profiles; redesign representation as needed. |
| T04 | Line pressure, temperature/BARO/throttle factors, pressure floors and engagement/shift shaping | **Pending** | Owner review | — |
| T05 | Fast force-current feedback and current reference/driver command | **Keep** | Delegated | Keep current-driver/protection contract if electronic automatic control is admitted. |
| T06 | Shift/pressure adaptive cells, learning reasons/classification, retained checksum | **Pending** | Owner review | — |
| T07 | Electronic TCC qualification, slip target, apply/release ramps, throttle events and timers | **Pending** | Owner review | — |
| T08 | Nonelectronic TCC and shared output path | **Pending** | Owner review | — |
| T09 | Shift-solenoid requests and shared actuator publication | **Keep** | Delegated | Keep qualified driver/output contract if equipment is admitted. |
| T10 | Transmission torque/spark reduction, coolant/range/shift modifiers | **Pending** | Owner review | — |
| T11 | Shift lamp, gear indication, manual gear behavior and vehicle speed governing | **Pending** | Owner review | — |
| T12 | Transmission-specific fault detection, reaction and service | **Keep** | Delegated | Keep applicable transmission fault detection and response. |
| E01 | EGR demand, valve position feedback, closed-reference learning and flow fraction | **Pending** | Owner review | — |
| E02 | Canister purge qualification, duty/adaptive control and fuel-vapor effects | **Pending** | Owner review | — |
| E03 | AIR injection, shared-output stages, catalyst estimate and related protection | **Pending** | Owner review | — |
| E04 | Manifold tuning, A/C input/request and auxiliary/lamp outputs | **Pending** | Owner review | — |
| E05 | Equipment-specific fault monitors and emissions-related feedback/trim dependencies | **Keep** | Delegated | Keep applicable equipment monitoring and feedback dependencies. |
| D01 | Engine sensor, mixture, speed, supply, ignition/EST and feedback fault monitors | **Keep** | Delegated | Keep protective engine monitoring. |
| D02 | Transmission range, brake, temperature, current, speed-ratio/slip, solenoid, TCC and shift diagnostics | **Keep** | Delegated | Keep applicable transmission monitoring. |
| D03 | EGR/emissions fault monitors, closed-loop faults and actuator-feedback tests | **Keep** | Delegated | Keep applicable emissions/feedback monitors. |
| D04 | Fault reaction masks, override gates, degraded operation and recovery | **Keep and modify** | Delegated | Retain protective response and recovery; reorganize arbitration later. |
| D05 | OEM diagnostic codes, lamp/flash reporting, aging, clearing, retention and checksums | **Keep and modify** | Delegated | Keep diagnostics and integrity; adapt representation and reporting later. |
| D06 | Legitimate OEM service queries, local service overrides, status and cleanup | **Keep and modify** | Delegated | Keep legitimate service and cleanup; redesign bounded authorization/ownership later. |
| D07 | Factory manufacturing-test dispatch, output cycling and test-only modes | **Omit and replace** | Delegated | Replace manufacturing-test mechanism with a separately qualified, bounded bench/service facility. |
| D08 | Arbitrary factory RAM-code upload/callback, raw unrestricted execution | **Omit** | Delegated | Omit unrestricted runtime RAM-code execution; legitimate update/calibration services are separate. |
| D09 | External extension hooks and optional supplied-code connection/signature probe | **Pending** | Owner review | — |
| D10 | Retained configuration, learned fuel/idle/transmission state, diagnostic log and boot validity | **Keep and modify** | Delegated | Keep persisted-state validation; new versioned representation to be specified. |
| C01 | SCI baud/framing, receive/transmit state, queue/interrupt admission and checksums | **Keep** | Delegated | Keep qualified SCI transport; packet choices C02/C03 remain open. |
| C02 | ALDL stock packet readout, service IDs, data field definitions and diagnostics | **Pending** | Owner review | — |
| C03 | Custom telemetry, calibration access, logging, live tuning and definition generation | **Pending** | Owner review | — |
| C04 | Firmware update/programming and image integrity, calibration transfer/rollback | **Keep and modify** | Delegated | Keep image integrity and recovery requirements; programming/loader capability unqualified. |
