# Whole-controller equivalence: first executable gate

This is an initial persistent post-boot dispatcher domain, not a claim of
whole-controller equivalence. The ROM side executes the actual committed
BMHM instructions at 7989 through the 7A84 boundary, including all callees
and catch-up. The C side runs the canonical pcm_dispatcher, with resident
fuel, slow-slot and transmission-input opt-ins and no supplied task callbacks.
The two sides receive identical initial bytes and immutable device samples;
neither receives state from the other. A strict common comparator reports
incomplete execution, ordered device-write and retained RAM differences.
The test preserves both controller states between epochs.

The fixture reuses existing source-test calibration and named-RAM maps.
Those maps are scoped, not a complete ownership or device contract. An
initial projection mismatch is inconclusive, not silently normalized away.
Immediate ADC readiness, frozen timer samples, absent extension code and
no asynchronous arrivals define this first domain. Any unmapped access,
nonreturn, missing task, or unknown external execution is not a match.
Pressure/TCC now uses the staged canonical resident opt-in; its coverage and
provider limitations remain open. The documented F5CF write to 0F00 is a
raw logical device transaction; its physical meaning is not asserted.
No native C binary or physical actuation is involved.

Run from the repository root:

```sh
cmake -S pseudo-source/whole-controller -B build/controller-probe
cmake --build build/controller-probe --parallel 2
timeout 180s python3 pseudo-source/whole-controller/compare_controller.py \
  build/controller-probe/pcm_controller_probe --out build/controller-evidence
```

A red probe is expected until the coherent owner/calibration provider,
pressure/TCC, and other joined behavior discrepancies are resolved. The
report is diagnostic evidence, not a relaxed acceptance criterion.

## Expansion sequence

1. Resolve first dispatcher divergences and exercise all 160 phase values.
2. Join the AE85 service tail; preserve service expiry/override and recovery.
3. Complete the reset-to-WAI trajectory, including retained checksums and
   ordinary vs manufacturing admission. Start both adapters from reset.
4. Admit actual REF, OC1, TOC3 and SCI events at feasible timing boundaries;
   preserve pending, nested and aborted contexts and delayed ADC/device effects.
5. Expand to cold start, warm closed loop, throttle/load transitions, DFCO,
   PE, knock, shifts, TCC, faults, recovery and ALDL histories with shared
   immutable stimuli. Compare all retained state and external outputs; do not
   use a set of isolated routine passes as a whole-controller certificate.

No recovery of original external test programs or native target compilation
is required for the absent-module logical domain. Physical device timing
and enabled external code remain explicitly bounded external obligations.

## Empirical replay

Three real 12-row contiguous excerpts are committed in empirical/; their
source hashes and original row numbers identify them. The complete user-held
40,034-row normalized corpus can be supplied via repeated --empirical paths.
No geographic coordinates or controller outputs are committed in excerpts.

```sh
python3 pseudo-source/whole-controller/compare_controller.py build/controller-probe/pcm_controller_probe --empirical pseudo-source/whole-controller/empirical/2026-08-19_16.58.52.csv --epochs 160 --out build/empirical-evidence
```

The four virtual channels are routed only to the documented ADCTL 14 TPS,
MAP, O2 result registers and mux 2/control 1 or mux 1/control 11 battery
ADR4 reads. The voltage/pressure scales are provisional scenario assumptions,
not a verified ADX or physical ADC calibration. Other conversions retain the
existing fixed fixture. RPM and temperature are retained as context only;
no REF/IRQ events are synthesized. The 10 ms grid is illustrative and stops
before a stale observation or beyond the recording. Each recording starts
independently. All normal strict comparator checks remain enabled.
