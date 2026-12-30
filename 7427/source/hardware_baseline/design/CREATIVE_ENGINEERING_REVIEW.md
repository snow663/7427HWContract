# Native 7427 — creative engineering review record

**Stage B, concept review:** owner submissions received for all 36 questions.
This completes the questionnaire, not final design approval. The submission
contains 32 named choices and four write-ins; I22 explicitly postpones the
R6 integration decision. The R6 donor and several interface details remain
open. The [82 OEM dispositions](OWNER_REVIEW_DECISIONS.md) and
[original proposal](OEM_SYSTEM_DESIGN_PROPOSAL.md) are unchanged.

Source: [unaltered returned answer JSON](7427_creative_review_answers.json);
schema `7427-creative-review-v1`; target `GM 16197427 native 7427`;
exported `2026-12-30T01:45:28.499Z` (UTC).
SHA-256: `b079cddb8c9a147dffda6e3fb43cf2cc3cd439a259f5a10b2f0dc3a8b6588cc1`.
The [questionnaire](7427_creative_review_questionnaire.html) is retained as the
original unselected review form.

## Submitted responses

The selection labels and note text below are transcribed from the owner
export. The original JSON retains exact whitespace. In the table a dash is
an absent note. No unresolved choice is silently converted into a final
decision, and the analysis following the table is an engineering
interpretation/recommendation for review, not a new owner selection.

| ID | Topic | Owner selection | Owner note |
|---|---|---|---|
| A01 | First supported configuration | Your manual 454 TBI as the first profile, with a general configurable core | I want the core to have more flexibility in configuration control |
| A02 | Shared engine geometry | Other / my own approach | Each element should be entered via calibration data. Ie none of these should be hard coded directly in firmware. Also there should be an easy way to swap between calculation of bpc from ifr, fuel pressure and displacement characteristics and using bpc as a calibration parameter itself like the older systems did. Toggle between them with a config bit |
| A03 | Calibration design philosophy | Derive each from physical model and accuracy/error budget; allow nonuniform axes | I'm not so sure about the tables each having their own derivative that could present a large CPU overhead and eat space in rom. I think non standard axes across various tables is fine and possibly even non linear axes if it's more accurate to the model it represents. We want accuracy and resolution here |
| A04 | Acceptance rules | Other / my own approach | Compare a range of inputs and see if the outputs differ as expected rather than how well they coincide |
| H21 | Scheduling model | Hybrid: short hardware ISRs, event release and fixed periodic foreground tasks | — |
| H22 | Timebase and task rates | Absolute timer deadlines; independent rate groups and engine-event releases | — |
| H23 | Priority and contention | Hard deadlines ordered by measured hardware requirements; deterministic foreground priority | — |
| H24 | Overrun behavior | Account for every deadline miss; shed nonessential logging/service; defined protective response | — |
| H25 | Shared state and publication | Minimal shared RAM with carefully documented access and atomic updates | — |
| H26 | Implementation organization | HC11 assembly for measured hot paths, structured modules and executable reference models | Could also attempt to write it directly in hex but that sounds like it'd be hard |
| S21 | Signal representation | Hybrid representation per signal, with physical units as the public interface | — |
| S22 | Signal filtering | Per-sensor low-cost filtering sized to noise and lag; separate fast estimates where justified | Adaptive filtering may be a handy tool to keep in the belt |
| S23 | RPM and engine events | Timestamp valid reference events; separate instantaneous period and filtered RPM estimates | — |
| S24 | VSS and manual gearing | Qualified VSS pulse/period estimator with glitch rejection and confidence; optional RPM/VSS gear inference | Estimate road speed from rpm when throttle is open and map is above a threshold. Lag filter it |
| S25 | Optional sensor support | Broad optional sensor matrix, including fuel pressure and other supporting measurements | Each as an expansion option enabled by a config bit. And  each input tied to an unused suitable ECM input |
| F21 | Primary air-charge model | Other / my own approach | Let's go with a speed density mass estimate with a configuration mode for using either  ve, map, and temp or a PW lookup table with temp and map/TP modifiers |
| F22 | Injector characterization | Flow at reference pressure, voltage-dependent offset, measured short-pulse behavior; optional pressure correction | — |
| F23 | Mixture targets and operating modes | Lambda internally; fuel-specific stoichiometric AFR; explicit qualified target arbitration | — |
| F24 | Transient fuel replacement | Compare both using measured excursions; adopt the smaller model that passes | — |
| F25 | Fuel delivery strategy | Mass-per-event request independent of sync/async selection; qualified delivery policy and hysteresis | — |
| F26 | Short-term feedback | Keep OEM NB method initially; add WB as another selectable mode | Keep full OL and idle OL selectable |
| F27 | Long-term learning | Bounded adaptive surface indexed by meaningful operating coordinates, with confidence and eligibility | — |
| K21 | Base advance model | Calibratable load/RPM advance surface with separately justified environmental corrections | — |
| K22 | Spark corrections and arbitration | Separate base, idle/transient, knock and protective requests with explicit priority and bounds | — |
| K23 | Ignition configuration | Qualified existing HEI/EST reference and bypass method first; model other hardware separately | — |
| I21 | R6 source identification | Identify the current R6 donor from repository history and confirm with owner | — |
| I22 | R6 integration boundary | Other / my own approach | Come back to this |
| I23 | Accessory and takeoff load | Feed-forward qualified load estimates plus bounded feedback and spark coordination | — |
| I24 | Idle adaptation and recovery | Keep adaptation disabled for first bench model; characterize response before enabling learning | Configure bit for this |
| P21 | Transmission scope | Manual/engine-only profile; keep qualified inactive driver interfaces and independent factory reference | — |
| P22 | Equipment profiles | Distinct separately validated equipment-specific firmware builds | — |
| P23 | Protective limits | Independent safety/limit arbitration using qualified limits, inputs and output authority | — |
| D21 | Fault and persistent-state architecture | Versioned records, validity and reset policy; explicit fault lifecycle and recovery | — |
| D22 | Bench/service replacement | Separate purpose-built bench firmware; no runtime actuator tests in application | Use a configure bit to enable and allow it to be requested on or off via aldl |
| D23 | Telemetry and live calibration | Retain stock-compatible ALDL while adding versioned custom telemetry and generated definitions | — |
| D24 | Development evidence | Bench timing and raw signal traces first; then engine model and instrumented response data | — |

## Working architecture inferred from the answers

This is a proposed organization of the selected requirements. It is not a
final module specification, implementation approval, or evidence of vehicle
readiness. Hardware resource limits, deadline budgets, signal range and
electrical qualification remain binding. The first development profile is
the manual 454 TBI, but no engine-specific calibration value is embedded in
generic code.

### 1. Configuration, data and validation (A01–A04, P21–P23)

- Engine geometry, displacement, relevant injector/fuel characteristics,
  reference/event-profile selection, and calculation-method selection belong
  to validated calibration data. Configuration should be independently
  versioned and human-readable through generated definitions. Hardware
  capabilities, fixed addresses, vector bindings, driver contracts and
  protective limits cannot become arbitrary writable calibration values.
  An unsupported configuration must be rejected, not improvised.
- Use one common core and separately qualified equipment-specific build
  profiles (P22). Within a supported build, calibration flags select admitted
  features and algorithms without a firmware rewrite. Keep build capability,
  persistent user configuration, runtime availability and protective
  authorization distinct; a bit cannot create a hardware capability.
- Select scale, range and resolution from each physical error budget.
  Permit table-specific, including nonuniform, axes. Reuse lookup,
  interpolation and other arithmetic kernels. Do not require separate
  implementations, precomputed derivative/slope tables, or extra ROM for
  each map absent evidence of a net accuracy/workload benefit. The owner
  note on per-table derivatives must be clarified before choosing a format.
- For controlled input and semantically mapped calibration sweeps, define
  the expected difference between candidate and factory outputs before
  comparison. Where a correction is intended, evaluate the signed/absolute
  difference against the intended physical model and ideal or independent
  measured reference as applicable, rather than optimizing agreement
  blindly. Where no behavioral change is intended, the expected difference
  is zero within a declared tolerance. Compare final command cadence,
  coherent state histories and deadlines too; bound error and CPU workload
  separately. This honors A04 without relaxing the factory non-regression
  or same-or-lower workload rule.

### 2. Hardware foundation and scheduler (H21–H26)

- Preserve the required initialization/vector/hardware allocation and build
  a deterministic hybrid scheduler: short time-critical ISRs, independent
  engine-event releases, absolute timer-deadline periodic rate groups,
  bounded foreground jobs and measured priority order.
- For each job specify trigger, data age, deadline, shared-state owner,
  memory/stack, worst-case or bounded cycle cost, and overrun response.
  Shed optional telemetry/service before required control work; every
  deadline miss must be visible and handled by an admitted protective
  policy. Do not infer actual E-clock frequency from a simulator count.
- Favor minimal shared RAM with documented ownership and atomic update
  rules; select an appropriate coherence mechanism only when necessary.
  Use physical-unit interfaces and efficient internal representations.
- Adopt structured HC11 assembly with executable reference models for
  performance-sensitive work. Direct hexadecimal encoding is a possible
  build artifact or verification aid, not the recommended source
  representation; use a verified assembler/emitter and reproducible
  linked image. No compiler, RAM layout or exact task rates are selected
  yet. Use the existing simulation foundation without expanding output
  authority.

### 3. Acquisition and estimated state (S21–S25)

- Carry efficiently scaled data internally with explicit units, age and
  validity at the public interface. Tailor inexpensive filtering to each
  signal, preserve fast paths where required, and test adaptive filtering
  only where its benefit justifies the additional cost.
- Timestamp valid reference events; maintain separate instantaneous period
  and filtered RPM estimates. Handle timer wrap, lost events, and invalid
  period states explicitly.
- Replace VSS processing with qualified pulse/period estimation, glitch
  rejection and confidence; optionally infer gear from RPM/VSS. The owner
  also requests an RPM-derived estimate of road speed above calibrated
  throttle/MAP conditions with a lag filter. This must depend on a
  validated gear/ratio, tire/transfer configuration and credible coupling;
  open throttle and high MAP alone cannot prove clutch engagement. Mark
  the estimate separately from measured VSS and invalidate it when
  assumptions fail. Define later whether it may be used for reporting,
  fallback or other expressly qualified consumers; never substitute it
  silently into a protective decision.
- Prioritize a broad optional sensor capability matrix (including WB, MAF
  and fuel pressure candidates). Each feature requires a configuration
  enable and a separately qualified unused, electrically appropriate PCM
  input, transfer function, diagnostics and fallback. Do not allocate
  actual channels or connections before tracing.

### 4. Fuel calculation (A02, F21–F27)

Provide two independently selectable **base fueling methods**, behind a
common fuel-demand and delivery interface:

| Method | Owner-requested concept | Proposed boundary |
|---|---|---|
| Physical speed density | VE, MAP and charge temperature; mass estimate | Produce an air/desired-fuel-mass estimate using the selected geometry and mixture target. |
| Pulse-width lookup | PW lookup plus temperature and MAP/TPS modifiers | Treat the table as a separately calibrated reference demand; define axes, units, which corrections it already contains and how to normalize to the shared demand interface. Do not double-apply density or injector corrections. |

Independently support **two BPC sources**, selected by a configuration
bit: a direct legacy-style BPC parameter, or BPC calculated from injector
flow, fuel pressure and displacement characteristics using the appropriate
reference conditions and the defined BPC semantics. These choices must
not be conflated with the speed-density versus PW-table selection. Define
a compatibility matrix, exact units, scaling and conversion once the
model is specified; no formula or constant is assumed from a different
mask/controller. Do not presume every combination of the two switches is
meaningful until the reference-demand interface is established.

- Characterize flow at reference pressure, voltage-dependent offset and
  measured short-pulse behavior, optional pressure correction. Use lambda
  and fuel-specific stoichiometry internally; maintain explicit target and
  operating-state arbitration. Distinguish fuel mass from electrical
  pulse duration and avoid applying injector corrections twice.
- Compare an interpretable transient reservoir/film model and a low-cost
  TPS/MAP-rate correction against measured response; adopt the smaller
  model that meets the accuracy, stability and timing target.
- Keep demand independent of sync/async routing, use qualified delivery
  hysteresis and preserve the native ASIC command interface. Measure
  transition behavior, delivery cadence and limits.
- Retain the existing narrowband algorithm initially, add selectable
  wideband feedback, and provide independently selectable full-time
  open-loop and idle-open-loop modes. Specify precedence and neutral
  learned/short-term trim behavior before selecting bit assignments.
- Replace long-term BLM with a bounded adaptive surface, confidence and
  eligibility policy. Preserve the distinction between learned state and
  calibration; do not enable adaptation before its qualification.

### 5. Spark and idle (K21–K23, I21–I24)

- Retain the qualified HEI/EST reference and bypass method initially,
  with base load/RPM advance and justified environmental corrections.
  Make idle, transient, knock and protective arbitration explicit;
  preserve the native output contract.
- The desired idle, feedback and follower functions are intended R6
  substitutions (I03–I05 from round one). I21 calls for identifying the
  actual donor from history and confirming it. I22 is explicitly deferred.
  Do not port, assume a particular R6 algorithm, or set its integration
  boundary yet.
- Investigate feed-forward accessory/takeoff load estimates, bounded
  feedback and spark coordination. Initially keep idle adaptation
  disabled during the bench model. Add a validated configuration enable
  for later use when eligibility, limits, reset and learning behavior
  are established.

### 6. Equipment, diagnostics and interfaces (P21–P23, D21–D24)

- First profile: manual/engine-only, with qualified driver interfaces
  retained but unadmitted transmission outputs unavailable. The independent
  factory reconstruction retains all required OEM functions.
- Use a separately qualified build-capability profile for equipment
  combinations, with the shared core and calibrated feature selection
  within each admitted build. Preserve mandatory engine/hardware
  protection, required compliance functions and applicable monitors;
  omission choices are scope decisions, not clearance to defeat them.
- Central independent protective/limit arbitration, versioned state,
  explicit fault lifecycle, validity and recovery. Preserve stock-compatible
  ALDL as admitted alongside versioned custom telemetry and generated
  XDF/ADX definitions; schedule telemetry under the control deadline budget.
- D22 selects separate bench firmware without runtime actuator tests in
  the application, but its note requests a configurable enable and
  ALDL on/off request. Recommended reconciliation: a separately qualified
  bench image/build has the test-service capability; a configuration
  enable and bounded ALDL request inside that image can control test mode,
  subject to independent interlocks, timeouts and safe stop. The application
  image has no such runtime actuator-test authority. Confirm this
  interpretation before specification; no actuator operation is authorized.
- Prioritize qualified bench timing and raw signal traces before engine-model
  and instrumented response comparisons. Keep factory simulation and
  comparator evidence available throughout.

## R6 source investigation (I21)

A filename/path review of the current staged workstream tree and a GitHub
search of repository branches, indexed files and commit messages for R6
did not establish the owner's intended idle donor. The name
[`firmware-contracts-r6`](https://github.com/snow663/7427HWContract/tree/firmware-contracts-r6)
was found, but its README identifies stock BMHM contracts/reconstruction
and a separate manual-idle Rev B development candidate, not an identified
owner R6 idle implementation. The local
[hybrid code history](../../../../7060-7427-hybrid/D8-Code-History.md)
documents V6 R4, not a confirmed R6. A search of the historical
`snow663/7427D8Port` repository for R6 did not return a match. These are
limited searches, not proof no R6 exists; neither candidate is admitted
as the donor. Obtain a filename, branch, commit or owner-supplied BIN/source
and hash before I22 or its functional port review.

## Final architecture review — unresolved decisions

The following are targeted clarification/evidence items, not another
unnecessary pass through the 82 dispositions.

| Topic | Outstanding question | Suggested disposition and next evidence |
|---|---|---|
| I21 / I22 | Which exact R6 donor, and what must stay behaviorally unchanged during the initial port? | Identify/pin the donor and compare its three selected modules against native hardware/timebase. I22 is intentionally deferred by owner. |
| D22 | Does the ALDL-requestable bench mode exist only in the separately qualified bench image? | Yes recommended; config bit and bounded ALDL request are not sufficient authorization for live application actuator tests. |
| A03 | Did the reference to per-table derivatives mean separate interpolation/axis code or stored slopes/derivatives? | Share kernels and descriptors; use nonuniform axes where accuracy needs justify them; benchmark any per-table derivative data before adoption. |
| A02 / F21 / F22 | What units/reference condition define direct BPC, derived BPC, and the PW lookup output? Which axes should PW use? | Treat this as a functional model review: declare if PW is base/effective or final command, where MAP/TPS and charge-temperature corrections belong, and compatibility of the two method switches. |
| S24 | How will a valid gear/ratio and coupled drivetrain be established for estimated road speed? Is the estimate reporting-only or a qualified fallback? | Use explicit confidence and measured-VSS preference; no unqualified estimate in protective/actuation logic. |
| F26 / F27 / I24 | What is the precedence and trim policy for full OL, idle OL, NB, WB and the two adaptation enables? | Define a small explicit configuration/state matrix, neutral trim behavior where feedback is unavailable, and separate learning eligibility/reset rules. |
| A01 / A02 / S25 / P22 | Which initial engine/reference families and optional sensors can the actual hardware support? | Start manual 454, keep calibration parameterization; inventory pin paths and allowed interface types, and build capability flags from evidence. Defer unsupported combinations. |
| H21–H26 / D24 / A04 | What exact deadlines/rates, RAM/ROM/stack, table resolution and comparison tolerances meet the goal? | Derive from hardware and factory traces, calibration sweeps and per-function error budgets. Agree on expected deltas, not merely matching by calibration, before implementation. |

Once these are settled, write the final module requirements, configuration
schema, state/ownership contracts, resource and deadline budgets, and
baseline-vs-replacement tests. Then hold final architecture review before
implementing or changing the existing simulated hardware foundation.
