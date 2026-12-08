# Standalone 7427 firmware bring-up

This is a self-contained firmware starting point for the GM 16197427 PCM with
MC68HC11F1-compatible hardware in normal expanded mode. It assembles and links
without a stock ROM, resident routines, calibration, or C runtime.

## Build

With GNU make and the HC11 GNU binutils on PATH (Debian package
`binutils-m68hc1x`):

```sh
make -C source/standalone_pcm
```

Set `CROSS=/path/to/m68hc11-` for a toolchain outside PATH. The `build/`
directory contains the target ELF, address-bearing S-record, raw binary,
linker map and disassembly. The raw binary begins at CPU address `$7100`
and ends at `$FFFF`. Its length is `$8F00` bytes. Programmer chip offsets and
CPU addresses must be mapped for the specific ROM or emulator setup.

## Hardware foundation

- The reset path sets SP to `$03FF`, relocates the F1 register block from
  `$1000` to `$3000`, and programs OPTION, TMSK2, OPT2 and BPROT before
  using the stack or clearing RAM. It then applies the four stock F1
  chip-select register values.
- The linker reserves `$0300–$03FF` for stack and places named state in
  internal RAM below it. Startup clears only the allocated state. The
  linker checks that the boot image includes all 21 vectors at
  `$FFD6–$FFFF` and has no initialized RAM data.
- OC3 is polled with compare pin actions and timer interrupts disabled.
  The deadline advances by 512 timer counts each tick, modulo 65536.
  With the stock divide-by-16 prescaler, that is 8192 E-clock cycles.
  The watchdog service sequence runs once per completed loop.
- The falling-edge REF IRQ at `$FFF2` reads the ASIC period at `$3FC0`
  and returns with RTI. For the BMHM V8 scale, RPM is the integer quotient
  `983040 / period`. The first edge after reset or dropout primes the
  interval. Period words below 16 or equal to `$FFFF` clear RPM validity.
  After 128 heartbeat ticks without REF (about 262 ms at a 4 MHz E-clock),
  firmware clears validity and RPM while retaining the last raw period.
- A bounded ADC poll reads the BMHM primary TPS, MAP and oxygen-sensor
  channels. A timeout clears validity and leaves the last good readings
  in RAM. The reset, COP reset and clock-monitor reset vectors enter
  startup with distinct cause codes. Except for REF, other vectors trap
  and stop servicing the watchdog.

| Address | Debugger symbol | Meaning |
|---|---|---|
| `$0000` | `reset_cause` | 1 normal, 2 COP, 3 clock monitor |
| `$0001` | `trap_seen` | Unexpected-vector marker, cleared on reset |
| `$0002–$0003` | `heartbeat` | Big-endian tick count, wraps at 65536 |
| `$0004` | `adc_valid` | 1 when the latest conversion completed |
| `$0005–$0007` | `raw_tps`, `raw_map`, `raw_o2` | Unsigned ADC counts |
| `$0008–$0009` | `ref_events` | IRQ count, wraps at 65536 |
| `$000A–$000B` | `ref_period` | Latest raw ASIC period word |
| `$000C–$000D` | `engine_rpm` | Integer RPM, zero when invalid |
| `$000E` | `ref_age` | Heartbeat ticks since REF, saturates at 128 |
| `$000F` | `ref_valid` | A usable period is available for diagnostics |

Multibyte fields are big-endian.

Register values follow the [stock reset trace](../../Semantically%20structured%20pseudo-source/modules/startup/7100_reset_prelude.pseudo.c)
and [factory decode contract](../../docs/analysis/FACTORY_EXTENSION_MEMORY_INTERFACE.md).
F1 register and vector definitions follow the [MC68HC11F1 data sheet](https://www.nxp.com/docs/en/data-sheet/MC68HC11F1.pdf).
The ADC command and result assignments follow the
[earlier input-acquisition trace implementation](../replacement_os/7427_inputs_miniide.asm).

## Verification and bench scope

Built with GNU HC11 binutils 2.44. The repository's functional simulator
executed all three reset entries, register relocation, recurring heartbeat,
ADC success and ADC timeout. Run `make -C source/standalone_pcm check` to verify the assembled REF path.
The regression fixture injects IRQ edges and period words. It covers
first-edge priming, RPM arithmetic, invalid periods, timeout, reacquisition,
IRQ return and register-window write exclusion. The simulator does not
establish exact F1 timing, physical chip-select behavior or electrical
output states.

This image is intended for an isolated bench with loads disconnected. Firmware
does not initialize the board output ASIC or issue injector, ignition, pump or
IAC commands. The IRQ uses the CPU's falling-edge latch and omits the stock
`$3062.6` strobes, `$306F` pump-associated write and OC1 scheduling.
On the bench, verify that a driven REF signal reaches IRQ and updates the
ASIC period with this reduced initialization. Power hold and ALDL remain
bring-up work.

## Synchronous injection dry run

The scheduler plans a fixed 66-count candidate on the first qualified REF edge
and then every other qualified edge. This exercises a two-shots-per-revolution
cadence under the BMHM V8 four-edges-per-revolution assumption. A skipped edge
clears the candidate. Invalid REF or dropout clears the candidate and resets
the divider. The fixed count is a simulator test value, approximately 1 ms
using the inferred BMHM pulse-width scale.

| Address | Symbol | Meaning |
|---|---|---|
| `$0010–$0011` | `sync_pw` | Candidate ASIC PW count for the latest REF edge |
| `$0012–$0013` | `sync_plans` | Number of planned shots, wraps at 65536 |
| `$0014–$0015` | `sync_plan_tcnt` | HC11 timer sampled when the latest shot was planned |

The [BMHM PW handoff trace](../../docs/contracts/EFI_PW_3FCE_CONTRACT.md)
identifies the final synchronous PW word store at `$8512` into `$3FCE`.
It does not establish whether the ASIC latches the word for the current
or following REF edge, or how its bank logic maps requests to physical
pulses. This build records the schedule in RAM. The regression checks
alternate-edge cadence, cut and restart behavior, and the absence of
writes to the external board register window. Bench comparison should
correlate REF, `$3FCE` writes and both injector outputs on the stock image
before connecting this schedule to the driver.
