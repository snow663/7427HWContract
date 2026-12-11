# Batch 50 — Main IAC, service and phase publication

Scope is the stock BMHM module-absent path. This batch follows the main idle
controller through its startup and running paths, three correction stages, and
service handoff. It joins the previously admitted slot 7 background, slot 9
slow IAC, scheduler and step/board paths. The frozen legacy C remains the
comparison input.

| Factory scope | Reviewed behavior |
|---|---|
| `$93D0–$9534` | Preserve optional `$1803` admission and native continuation, then service, reset, ignition and running decisions. The stopped seed writes the high bytes of both filters and selects a direct park target or the common flow conversion. |
| `$9537–$974F`, `$9247–$924F` | Gear and AC transitions use byte-wrapped delays and selectively apply pending cell transfers. Sample the switch through the board-input shadow, age timers, then qualify and filter RPM error before calling I, P and D in order. |
| `$99C5–$9C1F` | Preserve the six-byte local frame and its cold/integral aliases. Keep zero-on-entry delay admission, bounded flow updates and count-only reconciliation. |
| `$9C20–$9C95` | Select the P curve using gear, AC, integral admission and RPM sign. Drive overspeed applies a retained VSS hysteresis cap. The eight pointer words at `$9C96–$9CA5` are data. |
| `$9CA6–$9CFC` | Choose a derivative gain or direct target from the retained sign and RPM error polarity. An unchanged target high byte retains filter, sign and magnitude. |
| `$9752–$989B` | Compose airflow with stage-specific saturation, compute IAC fuel enrichment from the pre-follower base, then apply follower, DFCO, PE, BARO and kicker effects. Publish `$0008` with the native wraparound position interpolator. |
| `$A407–$A465` | Desired-RPM override normally returns to `$93E1`. Direct position, reset and kicker paths remove that inner return and reach the controller's caller. The kicker aliases `$9222/$923C` stay in their existing instruction modules. |

## Scheduler and output joins

The full TOC3 replay starts from saved phase 2. Step service at `$91A3` sees
count and target both at 5. The phase-3 ordinary pass writes `$B3` through
`$F411` to `$3062` before `$7A39` calls `$93D0`. The controller visits
`$99C5`, `$9C20` and `$9CA6`, then writes target 10 at `$9899`. The next
TOC3 entry moves the count to 6 and publishes `$B5`. Between those writes,
the scheduled transmission output updates the shared shadow's low gear bits.
Both IRQs restore the complete interrupted CPU state.

The service replay verifies both nested return addresses. Reset requests use
`$A3FA`. Direct service position uses the common `$9899` store. Kicker
commands call the on/off aliases and return through `$989B`. The desired-RPM
request resumes the main controller, then slot 7's `$989C` leaves the override
and the older stall threshold intact. Main C/ROM histories cover the slot 7
background and slot 9 follower/slow joins in both orders. The review also
links six legacy slot 9 component rows to the already admitted `$A2B0` module,
using the Batch 49 slow replay and its existing instruction ownership.

## Significant findings

- **SF-211 — The new target reaches a later step.** The observed phase-3 board
  write precedes the target publication. Phase 4 advances the count and
  publishes the updated electrical phase bits.
- **SF-212 — Service commands can discard one return frame.** Direct target,
  reset and kicker escape the main controller. Desired RPM returns normally
  and is retained by the later background request calculation.
- **SF-213 — The sampled switch can leave a timer without a retained flag.**
  `$9247` only changes carry. The enabled switch branch can seed the adder and
  timers before the common path clears the transient flag at `$96BF`.
- **SF-214 — Integral reconciliation can edit the count without a phase step.**
  The qualified paths at `$9B10/$9BD6` edit `$0007` without an IAC phase or
  board write. The integral stack frame is released on every exit.
- **SF-215 — Equal derivative target preserves older state.** Only a change
  in the filter high byte's target can enter the update; equality retains the
  fraction, derivative sign and published magnitude.
- **SF-216 — Position conversion wraps a falling table delta.** The native
  rounded conversion uses an unsigned byte difference and byte addition.
  The upper endpoint accesses the adjacent knot with zero fraction.
- **SF-217 — IAC enrichment is sourced before the follower.** `$087F` uses
  the positive change of the base composite. A later follower carry skips the
  DFCO correction and joins the PE cap.

## Verification and boundaries

Twelve semantic modules add 881 rooted instruction starts. The main C/ROM
suite checks all flow words against stock and falling tables, retained filter
and correction state, service entry states, and joined background/slow
histories. The four native tests check scheduler and board order, nonlocal
service frames, background RPM override retention and both switch profiles.
Prior slot 7/9, step service and board modules are reused at their original
boundaries. The optional `$1803` body, target ABI and physical pintle response
remain separate. This review records software count and board publication.
