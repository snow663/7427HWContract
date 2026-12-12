# BMHM stock assembly

[bmhm-stock.s](bmhm-stock.s) is the consolidated assembly source for the
factory BMHM ($31) 7427 firmware. The assembler produces native HC11 code.
The C and instruction-labelled pseudo-C in the repository explain the
firmware and document its reviewed behavior.

| EPROM offsets | Contents |
|---|---|
| `$0000–$3FFF` | Unused EPROM bytes, filled with `$FF` |
| `$4000–$70FF` | Stock calibration and header |
| `$7100–$FFFF` | Resident instructions, embedded data, and vectors |

## Build and verify

Install GNU binutils with the HC11 target. From the repository root, run:

```sh
python3 tools/build_stock_assembly.py \
  --source source/stock_assembly/bmhm-stock.s --out-dir /tmp/bmhm-stock
```

Use `--tool-prefix` if the tools are outside PATH or have another target
prefix. The tools tested here were GNU binutils 2.40 with the `m68hc11-`
prefix. The verifier checks every byte of the assembled image before writing
`bmhm-stock.bin`. Its default reference is the repository's recorded ROM
evidence, checked against the known factory SHA-256. An original 64 KiB
`BMHM.BIN` can be supplied with `--rom`.

To regenerate the source from the audited decode maps and the same ROM
reference, omit `--source`. The resulting single file contains 14,523 rooted
instructions and 44 separately reviewed alternate instruction starts.
Calibration, pointer data, and bytes outside those instruction streams are
emitted as data. Labels retain their factory addresses for cross-reference
with the pseudo-source and the original HAC listing.

## Assemble an edited copy

```sh
m68hc11-as -m68hc11 --short-branches --fatal-warnings -o bmhm.o edited.s
m68hc11-ld -Ttext=0 -e 0 -o bmhm.elf bmhm.o
m68hc11-objcopy -O binary -j .text bmhm.elf bmhm.bin
```

Keep the original addresses unless you also update affected absolute
references, pointer tables, and index-based layout assumptions. Compare the
edited image to the stock baseline and run the affected ROM replays. The
baseline retains the factory optional-module gates and runs in the existing
stock configuration with the module absent. The lower 16 KiB of file padding
does not represent live CPU memory.
