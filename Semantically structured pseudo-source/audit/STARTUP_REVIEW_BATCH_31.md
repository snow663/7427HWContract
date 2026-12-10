# Batch 31 — Fuel inputs, crank delivery and scheduled handoff

Baseline `7d816d7`. Nine modules cover 283 new rooted starts. The already reviewed MAP-hold producer at $7DB6 joins the new TPS/O2/density prefix at $7DF1. This batch follows the same fuel replay through the optional resident governor actuator, crank and running admission, output selection and the phase-scheduled tail.

| Factory scope | Reviewed behavior |
|---|---|
| $7DF1–$7E4E, $B1CF–$B1EF | Save prior TPS, round the learned zero with a wrapped word, floor the raw subtraction and publish the normalized byte before any fault substitution. The lower oxygen threshold takes priority when the window is inverted. Apply lag and store O2 before the optional governor call and the subsequent density read/calculation. |
| $90D3–$9166 | Apply two scaled curves to the error, store the P/I terms, then reread throttle and target for sign. An increasing integral overflow selects $FF00. Target $FF clears the integral after duty calculation. The hard inhibit takes priority over the service override at the $306C publication. |
| $7E4F–$7EB1, $AE5C–$AE84 | Running admission checks authorization before entering $7EB2. Crank preparation writes history and battery-corrected seed before main-loop delivery gates. Crank skip goes directly to $852C. Authorization records a nonzero capture before the inclusive interval tests. |
| $858B–$8612 | Compute the period coordinate using only the low byte of the period multiplier. Crank pulse stages live stack words through the coolant, age and BARO gains. Carry on the first doubling saturates the result and bypasses TPS lookup. |
| $84F5–$852B | Store raw pulse, then add the offset with word wrap before the $7FFF limit. Zero skips the offset. The mode gate selects $3FCE injector word or $081F period-derived delay. Both paths join $852C on the original frame. |
| $852C–$8547, $8613–$863C | Choose oxygen/VSS or battery work from the current phase. The battery path can capture $3FCA before clearing voltage inhibit and checks phase again before choosing AFR learning or governor target. |

## Significant findings

- **SF-116.** TPS fault fallback changes the fuel TPS only after $B1CF updates the normalized TPS and the caller saves the previous fuel TPS. The oxygen lag publishes before a governor command, and the subsequent density calculation uses a fresh MAP read.
- **SF-117.** Start authorization and main-loop crank delivery are distinct. A rejected nonzero capture refreshes the baseline. A skipped main-loop crank invocation still writes the crank seed before jumping to the scheduled tail.
- **SF-118.** Publishing a pulse preserves three distinctions: the raw pulse at $024C, the adjusted word at $0250, and mode-selected hardware command or delay. Adding a two-count offset to $FFFF wraps to one before the upper-limit check.
- **SF-119.** The governor actuator's $FF target clears the integral after duty calculation. The tail reevaluates phase after battery work, which can change the next admitted callee without changing the already selected battery branch.

## Verification

The existing C-to-ROM suites passed 3,096 full-entry histories and 12,065 governor cases. The authorization, period and crank groups from the mixture suite passed 196,608 focused comparisons. The fuel-prefix host contract passed. Directed native cases verify TPS fault publication order, an inverted oxygen window, governor duty before density, wrapped authorization, gated crank delivery, injector versus delay publication, and a changed phase at the battery return. These are software replays with fixture bus values. The optional $1809 module, later AE and closed-loop bodies, physical fuel delivery and independent full equivalence remain open.

**Checkpoint.** Continue at the authorized running branch $7EB2, grouping MAP/TPS acceleration and the downstream running-fuel construction where the same replay covers them.
