# Batch 29 — Common I/O, board-control word and port publication

Baseline `2bbb793`. Combined review of the common-I/O routine, the $F3EE board-control update and its $F400 port tail. These three modules own 69 new instruction starts. The $F3ED delay leaf remains in its existing module.

| Factory scope | Reviewed behavior |
|---|---|
| $7BA7–$7BA9 | Call $F3EE before sampling MAP, VSS status or the brake input. The board path uses the $7BAA continuation. |
| $F3EE–$F3FF | SEI, read the full $3FFC word, execute the $F3ED RTS leaf and change only bit $0008. The bit is set when $0072.7 is clear. Write the word and fall through to $F400 on the original frame. |
| $F400–$F41F | Read $3060 and retain its $6F input field. Issue only the $90 output field from $004B to $3060, then rebuild $004B from the original input sample and issued bits. Copy the whole $004C byte to $3062, copy $3064 to $004D, and issue $004E to $3067. CLI defers maskable interrupt admission through RTS. |
| $7BAA–$7BF4 | Choose raw MAP, fixed fallback or calculated fallback. Either multiply/shift carry, the lookup-sum carry, or a result above the cap selects the fixed fallback. Read $4138 and replace it with $4137 when $0047.0 is clear. Publish the lag word at $01C3 and the carry-rounded byte at $01C6, allowing byte wrap. |
| $7BF5–$7C12 | Under SEI, save $3FFA at $0073/$0074. After CLI, test the captured A bit $04. Only a qualified timestamp different from $080D increments $080C and replaces the timestamp. Then call $7D21 and return. |

## Significant findings

- **SF-108.** The active-low board-control request is a masked word read/modify/write. The actual JSR/RTS at $F3F2/$F3ED accounts for 11 nominal E cycles and a temporary return frame. Fall-through to $F400 creates no second frame.
- **SF-109.** In the native fresh timer pass, $920A writes the IAC shadow, $7BA3 issues the current word, and $F411 then sends the whole shadow to $3062. The $3060 transaction has distinct input, driven-output and reconstructed RAM values.
- **SF-110.** MAP output rounding can wrap. The word stays $FF80 in the directed fixture while the rounded byte becomes zero. Immediately preceding the filter, carry from either fallback shift can force the fixed ROM value.
- **SF-111.** VSS admission uses the captured high status byte in A. Changing $0073 after the publication cannot retroactively select the VSS timestamp path. Equality retains the old count, while a qualified changed timestamp increments the byte modulo 256.

## Legacy comparison and verification

Reviewed the common-I/O, board-control, board-port, MAP input and VSS legacy bodies. Their stable-state decisions and transaction order agree with factory observations. The portable delay hides a real JSR/RTS and stack footprint. The host port and status fields abstract register-held snapshots. The MAP host profile chooses its gain as a scalar operation, while stock reads $4138 first on both paths. The reviewed notation preserves those effects. Existing fixed-address roles are sufficient.

Directed native replay checks the board delay and both frames, active-low control states, mixed $3060 versus $004B values, full ordered output from a timer IRQ through $F411, MAP carry and rounding endpoints, and VSS status and timestamp boundaries. The legacy board/I-O differential additionally sweeps complete word/byte domains and joined state histories, including selected callees. No physical peripheral settling, motor response or unrestricted interrupt schedule is established by the fixtures.

**Checkpoint.** Review the $7D21 brake filter and the remaining common-I/O callee boundaries next.
