# Batch 49 — Resident EGR and slot 9 slow IAC

Batch 49 admits the remaining resident EGR computations and command writer, plus
the slow idle paths reached through the same slot 9 replay. The existing
scheduler, EGR ADC feedback, speed filter, scaled lookups and fuel/spark consumer
modules retain their instruction ownership.

| Factory scope | Reviewed behavior |
|---|---|
| `$7B2F–$7B38` | Slot 9 calls demand `$CF16`, slow IAC `$A2B0` and the VSS filter `$D4DA` in order, then unwinds to `$7A51`. |
| `$CF16–$D03D` | Ordered hysteresis gates preserve later history if an earlier gate rejects. Load selection uses `$01CF` for selector 2, `$01C9` for 0 and `$01C0` otherwise. Two surface contributions use doubled, saturated math. The base request is published before the optional site and late service override. |
| `$D1F6–$D2B1` | Response-test admission clears the error byte, PI words and duty. Nonlinear mode copies the demand byte to duty and retains PI history. Linear mode retains the actual error/direction publications, proportional overflow cap, integral saturation and final high-byte output. |
| `$D03E–$D14D` | Both backpressure and position paths first clear the active-flow latch. Backpressure selects on either `$400D.2` or `$400D.5`. The other path qualifies using actual position in linear mode, or a live duty threshold in nonlinear mode. It then uses native FDIV, correction and filtering, publishing the fraction word at `$01B2`. |
| `$CDF7–$CE0F` | Writes the full command word at `$3FD8` with an invariant `$F0` high byte. Inhibit comes before running duty, stopped diagnostic force and zero. |
| `$9CFD–$9E98`, `$A2B0–$A406` | The running slow slot executes the throttle follower, hot-start/flow adjustment, divider aging, drive snapshot/limit and kicker diagnostic before the late phase gate on learning and reset. The separate main IAC entry remains pending. |

## Scheduler and consumers

Even phases call the existing `$D14E` ADC feedback at `$79FF`, duty at
`$7A02`, then the SCI service at `$7A05`. Phase bit 1 selects pressure or
flow. The flow call at `$7A11` follows duty on the same pass, before the
`$AE85` service. The odd path calls the common fuel task at `$7A19` and then
the command writer at `$7A1C`, ahead of slot dispatch at `$7A44`. Joined C/ROM
replays cover consumption of the retained flow fraction in fuel `$8032` and
spark `$A792`.

The native phase-9 trace records `$F000` at the board command before slot 9
stores zero and then the service value `$5A` at `$01AE`. It checks all three
callee frames and the dispatcher return. Phase 10 copies `$5A` into duty and
takes the pressure branch. Phase 11 publishes `$F05A`. Phase 12 executes
feedback and duty again, takes the nonlinear duty threshold at equality and
publishes flow. The trace runs real ROM from the scheduler call sites and
preserves state across phases. It stops at selected joins between passes.

## Significant findings

- **SF-205 — The board command can be older than the current demand.**
  The odd writer precedes slot 9. Duty updates on the intervening even phase
  and reaches the board on a later odd phase.
- **SF-206 — Service demand can overwrite a zero base publication.**
  The inhibit clears base demand before the `$D022` store. The late service
  path can replace it at `$D03A`. The board writer applies its own inhibit.
- **SF-207 — Response-test duty zero clears PI history in direct mode.**
  The test route runs before mode selection. Ordinary direct mode retains the
  PI history. The response-test route clears the error byte at `$01BA`, keeps
  adjacent `$01BB`, and clears the words at `$01BC` and `$01BE`.
- **SF-208 — The flow path retains native fractional-division behavior.**
  A zero divisor reaches FDIV and yields a saturated raw quotient. Subsequent
  rounding, BARO correction and lag still apply before `$01B2` publication.
- **SF-209 — Stopped force follows both inhibit and running selection.**
  Inhibit commands `$F000`, running selects `$F0xx` using the stored duty,
  and stopped diagnostic force commands `$F0FF`.
- **SF-210 — Phase bit 5 gates the tail of slow IAC.**
  Follower and preceding state updates run on a valid running pass before
  bit 5 can skip learning and reset.

## Verification and boundaries

- Four EGR roots and 334 instruction starts are admitted. The existing EGR
  tests also exercise the previously admitted ADC feedback and fuel/spark
  joins. The two suites passed 2,662 control/output and 8,950 producer
  comparisons across fixed edges, injected state changes and retained histories.
- Slot 9, slow IAC and throttle follower contribute 320 starts. The slow IAC
  suite covers these starts and the shared indexed-lookup entries. Its slot 9
  cases use boundary fixtures for EGR demand and VSS. The native phase replay
  executes the resident routines at both sites.
- Three native tests cover the scheduler/callee sequence, command priority
  and the response-test clear. The resident EGR chain is scoped with the
  optional module absent. The ROM call at `$1815` and return to `$D02C` are
  recorded for the audit. Physical actuator response, arbitrary interrupt
  interleavings and independent full-controller equivalence remain unverified.
