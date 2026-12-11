# Batch 45 — Scheduled shift observation and adaptive learning

Baseline `5d245d0`. This batch admits 587 rooted starts across nine modules. The native replay enters the live phase gate at `$7A35`, verifies the branch to `$B32D` and the two resident call frames, and returns to slot selection at `$7A44`. The alternate scheduler leg reaches slot selection without calling `$B32D`.

| Factory scope | Reviewed behavior |
|---|---|
| `$B32D–$B333`, `$B334–$B366` | Run movement detection before shift observation. Evaluate the three word thresholds and the retained movement delay in order. |
| `$B367–$B4B1` | Snapshot shift direction, initialize history, accumulate ratio, and qualify completion. The normal upshift completion publishes measured ratio, calls learning and diagnosis, then updates completion state. |
| `$B4B2–$B56A` | Accumulate retained disqualifying reasons, sampling the previously admitted `$E654` reaction gate and the reverse/hot reasons. |
| `$BA65–$BB5F` | Publish duration and signed error, select a step and publish `$00E1` before resampling classification and reason flags. |
| `$BB62–$BC3A` | Select the per-gear bank and bounded neighbors, apply phase/headroom and calibration clamps, then write eligible pairs of cell and checksum bytes. |
| `$F131–$F20C` | Apply first-use, per-gear duration, carry-return sensor/fault gates and evidence-counter limits for the long-shift diagnostic. |

## Significant findings

- **SF-183.** A word at or above any movement threshold sets `$0086.7` and clears `$00FF`. With all three below threshold and the latch set, `$00FF` increments before comparison. Equality with the delay keeps the latch set, and entry at `$FF` wraps to zero before the comparison. The observation-age byte `$00DB` suppresses its wrapping store.
- **SF-184.** The normal upshift completion publishes the ratio summary and short-time reason, calls `$BA65` and then `$F131`, and only then sets `$0085.7` and clears active/snapshot bits. Gear zero and downshift snapshots can finish on the separate age path.
- **SF-185.** The adaptive step is already stored in `$00E1` when the routine resamples `$0093` to choose the class gate. The ordinary path folds in the accumulated `$0090–$0092` reasons. The special `$0093.2` path can reach cell calculation directly. The replay separates the two branches with a controlled change during publication.
- **SF-186.** Each eligible cell store at `$BC2B` is followed by its checksum store at `$BC2D` while interrupts are masked. The checksum operand is staged before `SEI`. Across five adjacent writes in each directed gear-bank history, the sum of all cell bytes plus checksum stayed constant modulo 256 after each store pair.
- **SF-187.** The long-shift diagnostic requires measured duration strictly above the selected gear threshold, while the sensor comparisons inside `$F1DD` accept equality. A newly incremented evidence count at or above its limit sets the fault bit without writing that terminal count to the per-gear byte.

## Optional extensions

Stock reconstruction verifies the resident bypass and continuation when the module is absent and preserves the resident interface and return point for a supplied, returning extension. A supplied body belongs to extension compatibility, outside the stock reconstruction scope. See the repository firmware scope and EQ-14.

## Verification

- Shift control and its component entries passed **4,475 C/ROM comparisons** over **568 starts and 242 conditional outcomes**. The retained histories cover ratio crossing through each learned bank, ordered cell/checksum writes, state mutation fixtures and provider-failure prefixes.
- Movement and the already admitted `$E654` reaction gate passed **869 C/ROM comparisons** over **26 starts and 12 conditional outcomes**. The 19 movement starts are new. The seven reaction-gate starts retain existing ownership.
- Three native tests verify scheduler frames and return, movement-delay wrap and equality, learning/diagnostic order, and mask and checksum behavior across observed stores. The ROM comparisons use supplied sensor, fault and calibration state. Wider interrupt histories, actual hydraulic response and independent full equivalence remain open.

**Checkpoint.** Trace the scheduled pressure/TCC group at `$B56B` and its main pressure and current-reference routines in the existing ROM replay.
