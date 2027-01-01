# Power-latch shutdown, retained-memory validation and demand-gain restart

OS 16263425, exact 512 KiB donor SHA-256
`96944509df1f725a2b70af8ab8af9947c7fd7469efe9d9306679ac85ffd129cc`.

This extends the [demand-change latch lifecycle](delta_latch_lifecycle.md) from
reference-loss alone to a scheduler-driven, key-off-like **software** shutdown.
[Replay](trace_shutdown_retention.py) and [110 observations](shutdown_retention.csv)
use original ROM instructions, modeled external QSPI input and reference
events. No latch, gain, shutdown flag or timer is forced.

## Contract

| Software role | Original ROM/RAM relation |
|---|---|
| Supply-candidate input 1 | FF99C6 -> FF9D50 at 058830..058850 |
| Supply-candidate input 2 | FF99C7 -> FF9D51 at 0588A6..0588C6 |
| Hysteresis | C4E2 = 50 (strictly above sets), C4E3 = 40 (strictly below clears); equality holds |
| Shutdown admission | 058808 worker; both latches low, FF9BCF clear, FF9D6C minus FFAF8C >= C4DE = 720; 0588F2 writes FF9D54 = 2 |
| Final shutdown | After a further C4E0 - C4DE = 80 ticks: 058888 calls diagnostic shutdown aging 03F24C; 05888E writes signature 78AC5B06 to FFBE80 |
| Checksum commit | 058896 calls 0658D0; descriptor ROM 023080/023084 = FFBA00 / 05FE bytes; 064600 sums big-endian words modulo 65536; 0658E6 subtracts sum from included FFBEA4 |
| Logical reset | 05889C calls 056C2A; masks IRQs, RESET at 056C2E, JMP 020800 at 056C30 |
| Volatile initialization | 051C90 invokes bulk test/clear via 06429E; FF9C38/FF9C3A are outside retained block |
| Retention qualification | 0425B8 checks 78AC5B06; 062544/062558 calls 064600; 06255E tests sum; 0425C8 writes FF9D53 = 0 if valid, 1 if bad |
| Restart gain | 065E0C reads B486 temperature-based seed; 065E1C writes FF9C3A; 05AC74 subsequently sets FF9C38 on qualified reference processing |

Retained descriptor is a half-open byte interval [FFBA00, FFBFFE). Checksum
zero applies at the shutdown boundary, not indefinitely during live execution.
The inferred supply names describe software candidates only, not verified
connector pins or measured voltages. Scheduler timer units are ticks, not
asserted physical milliseconds.

## Observed chronological checkpoints

| Event | Timer / elapsed ticks | FF9C38 | FF9C3A | Other evidence |
|---|---:|---:|---:|---|
| Qualified running | 37 | 1 | 0DE7 | Both supply latches 1 |
| One supply low for 810 rounds | 847 | 1 | 0C10 | FF9D50=1, FF9D51=0; state 1, reset blocked |
| Both low admission | 1568 / 720 | 1 | 0AC5 | FF9D54 written 2; last-high timer 848 |
| Final shutdown | 1648 / 80 | 1 | 0A78 | Aging call, signature, sum 3F7A corrected by storing C086 at FFBEA4 |
| Reset wrapper boundary | 1648 | 1 | 0A78 | Signature 78AC5B06, sum 0000 |
| Valid retained restart | restart | 0 | 0DE7 | FF9D53=0, no destructive retained-block test |
| Corrupt retained restart | restart | 0 | 0DE7 | One bit flipped FFBA02; sum 0100, FF9D53=1, retained block tested |
| References requalify both restarts | 27 | 1 | 0DE7 | Running latch set in both cases |

Both restart cases preserve the exact application RAM snapshot captured at the
boundary (FF9800..FFBFFF), except for the intentional single-bit corruption.
The fixture stops **before** executing CPU RESET and resumes a new modeled CPU
at the original JMP target, 020800. The original startup code pattern-tests
and clears FF9C38 and FF9C3A even for valid retention. On the valid path the
retained checksum is tested before subsequent startup writes alter the block.
Both paths reseed FF9C3A and resume reference-driven operation.

This establishes the software relationship between the QSPI input path,
shutdown state, diagnostic aging, retained data integrity, startup and
transient-fuel adaptation. Not established: physical signal mapping, hardware
RESET/brownout behavior, actual keep-alive retention under removal of power,
alternate reset causes or complete IAC park completion (park state was 3).
The active boot signature BD38391D needs a separate alternate-reset audit.
