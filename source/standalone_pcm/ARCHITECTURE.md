# Standalone ECM architecture and hardware limits

## Product target

The firmware is a configurable engine controller hosted on the 7427 board. Its
first engine profile is a four-stroke V8 TBI using the 7427 REF input, dual
injectors and HEI EST interface. Engine algorithms and calibration are generic
where the board supports them. Hardware-specific drivers own all register and
ASIC transactions.

Cylinder count and displacement are engine properties, not guarantees of a
supported configuration. The firmware may represent 1–8 cylinders, but a
configuration is runnable only when the installed trigger source provides the
needed event timing and phase, and the 7427 can schedule the required injector
and ignition events.

## Architecture

```text
versioned calibration
        ↓
selected fuel and spark strategies
        ↓
normalized fuel / spark requests
        ↓
engine-position and event scheduler
        ↓
7427 capability-checked drivers
        ↓
HC11 registers, ASIC handoffs and board outputs
```

Each layer has explicit units. Fuel strategy computes fuel mass per engine
cycle or an equivalent normalized request. Injector characterization converts
that request to total commanded open time. The event scheduler apportions it
across events the hardware can produce. Spark strategy computes advance in
crank degrees. The position layer converts that to a timed event only when the
trigger provides a valid angular reference. Drivers translate timed requests
into the 7427's supported hardware commands.

Calibration uses named parameters and tables with explicit axes and units.
A human-readable tune is compiled into a versioned binary block. Strategy
selection determines which tables and fields are active. The editor and logger
share the same metadata for names, units, ranges and active strategy. Engine
geometry, sensor characterization, injector data and strategy tables remain
separate sections so a strategy change does not silently reinterpret unrelated
values.

## 7427 capability ledger

| Capability | Established in repository evidence | Configuration consequence |
|---|---|---|
| Processor | HC11F1-compatible map, relocated internal registers at `$3000`, internal RAM and timer/ADC/SCI | Target assembly and linker placement must respect the measured 7427 map |
| Analog inputs | HC11 ADC, board mux selection through PORTD and stock ADC command/result paths | Only traced mux channels can be offered as inputs; conversion, voltage scaling and sensor curves are separate settings |
| Engine reference | ASIC period word at `$3FC0`; CPU IRQ vector `$FFF2`; period is used by stock RPM and spark calculations | Present profile is distributor/ASIC reference. Missing REF means no valid RPM. Crank/cam decoding requires proven routed input hardware and a decoder |
| Synchronous fuel | Stock TBI final 16-bit PW handoff at `$3FCE` | Board exposes paired TBI-style command path in the retained stock driver. Per-cylinder sequential outputs are not established |
| Asynchronous fuel | Stock command at `$3FF2` with `$3FFC` trigger sequence | Separate packet/trigger path. Queue depth, latch timing and physical output relation need characterization |
| Ignition | Stock EST/bypass and ASIC timing handoff documented in driver contracts | Initial strategy must match HEI EST. Coil-on-plug or independent coil outputs require new physical drivers and routed channels |
| Idle air | Stock stepper command and phase path through ASIC/board latch | Supported as a stepper interface after electrical phase and travel validation |
| Pump | Stock boolean command through `$306F` | Preserve driver transaction and gate it with engine-state policy |
| Logging / tune connection | SCI and ALDL software paths exist in source evidence | Protocol and board transceiver must be brought up before live tuning; do not assume a direct PC electrical connection |

Repository traces establish software transactions, not every electrical behavior.
The validation state for each path belongs in the hardware output gate matrix.
A configuration is marked `supported` only after its required input and output
paths have both a software contract and the corresponding board measurement.

## Strategy compatibility and capability checks

Fuel load calculation and fuel delivery scheduling are separate selections.
Candidate load strategies are speed density, alpha-N and MAF. The board has
traced ADC/mux paths for analog MAP/TPS-class signals. MAF is available only
with a verified frequency input or a characterized analog MAF signal. Delivery
choices are limited by the installed driver. The current retained path supports
paired TBI command behavior. Batch or sequential port injection is not implied
by allowing a cylinder count in the engine record.

Spark calculation and ignition output are separate selections. A mapped
advance strategy can calculate a target for any represented engine geometry,
but the output profile must provide crank position resolution and an ignition
driver with the required event count. Current evidence supports an HEI EST
handoff. A distributor reference does not expose arbitrary individual-cylinder
phase scheduling.

Configuration validation reports missing hardware by capability, for example
`MAF selected, but no verified MAF input is assigned` or `sequential fuel
selected, but no per-cylinder injector outputs are available`. It must reject
unsupported combinations before calibration is activated. It must not silently
fall back to a different load or output strategy.

## First profile and next implementation boundary

The first profile describes the known 7427/454 TBI/HEI arrangement. It must
carry the trigger period conversion and reference-event interpretation as
profile data. The current bring-up's BMHM V8 RPM constant is a provisional
profile seed, not a universal engine formula. Establish its actual clock and
REF scaling against captured signals before treating RPM as physically
calibrated.

Next implementation is the configuration schema, profile validator and
calibration metadata. These can be developed and tested without enabling engine
outputs. Fuel mass calculation follows with explicit injector characterization
and units. The hardware driver stays the sole owner of `$3FCE` and all other
output transactions. Event cadence remains a driver/profile capability until
bench evidence identifies exactly what the board schedules and delivers.
