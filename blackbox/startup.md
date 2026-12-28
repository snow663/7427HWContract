# OS 16263425 · reset to the first shared I/O path

All PCs and source offsets below use a zero-based, big-endian view of the [identified image](reference.json). The 68k/CPU32 instruction interpretation is supported by matching reset vectors, indexed data, branch destinations and the VBR load. These are static observations. Actual interrupt sources and pins require board evidence.

The [cold-boot replay](reset.md) follows these entries through the first scheduler idle, then supplies modeled interrupts and checks the resulting port traffic.

## Two entries, two stack values

| File PC or slot | Evidence | Interpretation |
|---|---|---|
| `0x000000 / 04` | `0x00FFA000 / 0x00000800` | Initial supervisor stack and reset PC |
| `0x000800–0x00082A` | Eight immediate word writes | First eight rows of [accesses.csv](accesses.csv), in execution order |
| `0x000830` | `MOVEA.L ($0).L,A7` | Reload the initial stack pointer from offset zero |
| `0x0008B0` | `JMP $020800.L` | One boot path reaches the application here. The jump itself is unconditional when reached |
| `0x020800 / 02` | Clear A6 and load A7 from longword at `0x040000` | New stack pointer `0x00FFBA00` |
| `0x020808–0x020840` | Eight moves from constants at `0x023292–0x0232A1` | Includes repeated writes at absolute short operands `$FB40` and `$FB80` |
| `0x020848 / 4E` | `MOVEA.L #$40000,A0`, then `MOVEC A0,VBR` | Use the address of the second table as the vector base |
| `0x020852 / 58` | Call `0x042542`, then test word at `0x023BBE` | The image word is `0x0100`. Nonzero takes the call at `0x020860` to `0x066344` |
| `0x020866 / 6C` | Load A2 from `0x023BBA`, then `JSR (A2)` | The target `0x06340A` begins with calls to `0x06320C` and `0x0601E0` |

The distinction between the two uses of `0x040000` matters. The stack load reads **contents**. The VBR load uses the **address**. Both slot-1 entries still point to `0x000800`. Counting a change in the stack word, 253 of 256 entries differ. Slots 1, 6 and 7 are unchanged. Slots 6 and 7 hold zero.

For slots 2–255, the most frequent boot target is `0x000A50` (250 slots) and the most frequent application target is `0x056C2E` (244). Each begins with a RESET instruction and a jump, respectively to `0x000800` and `0x020800`. This describes instruction flow only. A RESET instruction and a hardware reset vector fetch have different effects.

## Four application vectors share a dispatcher

| Decimal slot | Offset from VBR | Stub | Callback in A0 |
|---:|---:|---:|---:|
| 25 | `0x064` | `0x056BA2` | `0x049BC0` |
| 65 | `0x104` | `0x056BB6` | `0x05EB86` |
| 87 | `0x15C` | `0x056B7E` | `0x065CB4` |
| 90 | `0x168` | `0x056B90` | `0x0614B0` |

Each stub raises the interrupt mask, saves D0–D7 and A0–A6, pushes a zero word and loads A0. Slot 65 falls through to `0x056BC6`. The other three branch there. At `0x056BE2` the shared code loads A1. A nonzero pointer and a state byte of 3 at 8(A1) select a path that saves A7 to 4(A1) and loads an alternate A7 before the callback.

At `0x056C00`, `JSR (A0)` calls the selected function. A stack word selects the return path at `0x056C02`. Zero restores the saved registers and executes RTE. The other path pops A6 and executes RTS. Four longwords at `0x056C10` contain the same set of callback addresses in a different order. The equality alone does not prove how that list is consumed.

## Slot 25 · level 1 autovector

| Operation | Boot | Application |
|---|---|---|
| Vector destination | `0x001396` | `0x056BA2`, callback `0x049BC0` |
| Read byte from `$9000.W` | Call `0x00208E` at `0x00139E`. Read at `0x002094` | Read at `0x049BCE` |
| Test bit 3 of copied byte | `0x0013A8` | `0x049BD8` |
| Branch if clear | `0x0013BC` | `0x049C06` |
| If set, source of word | `[0x0024CA]` | `[0x023B54]` staged at −4(A6) at `0x049BEC` |
| Write word to `$9000.W` | `0x0013B0` | `0x049BFA` |

On the set path, both source words are **0xE000**. The application first writes 1 to `$B2FC.W`, masks interrupts and stages the word. The intervening call at `0x049BF4` goes to `0x0651F8`. That routine writes two bytes in succession to `$FA27.W`, sets and clears bit 7 at `$8806.W`, writes two bytes in succession to `$C006.W` and returns. It contains no further call or explicit access to A6 or the staged local. Under ordinary stack semantics the staged value survives.

`$9000.W` encodes an absolute short address. Sign extension gives the CPU effective address `0xFFFF9000`. A 24-bit bus would expose `0xFF9000`. The [subsequent message trace](vpw.md) and PCM Hammer definitions support a J1850 assignment. Physical board decoding is unresolved. On this branch the **status read is 8 bits and the control write is 16 bits**. Preserve both widths. The bit-3-clear paths also read whole words from the same address.
