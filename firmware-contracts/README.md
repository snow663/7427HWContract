# 7427 firmware contracts — v1

A processor/board/implementation separation for firmware reconstruction and eventual
selective assembly linking. This is a machine-readable reference library, **not**
a replacement disassembler, a new ROM, or a firmware-wide proof of equivalence.
The first implementation is the user's **$D8 port V6 R6**, not $31.

| Library | Responsibility | Initial contents |
|---|---|---|
| `isa.json` | CPU architecture, independent of GM firmware | 307 MC68HC11 encodings, prebytes, addressing, lengths, nominal E-clock costs, CCR effects, register dependencies and stack/control operations |
| `hal.json` | GM 16197427 platform, independent of selected algorithm | 10 non-overlapping address regions, 132 indexed address records, conditional overlays, model vs silicon evidence, access and allocation policy |
| `abi/r6.json` | R6-specific bindings and executable semantics | 21 vector targets, 17 bounded routine slices, IAC state/scheduling handoffs, local may-effects, direct incoming/outgoing edges, MMIO cross-reference, unresolved control and data boundaries |

ISA and HAL source evidence is attributed to the repository baseline at
`6eb6512afb698684d28f41c567dbe4641e4c9125`; `build.py` reads the checked-out source
files. The source paths and baseline are recorded in the generated files.
Rebuild against that baseline plus this directory for reproducibility. The exact
64-KiB R6 reference image is identified by SHA-256
`0aa7bc219711c84ea04dca9318275425f2e16872bfab1c442df2df173a3bb066`.
The image is not included; supply your copy of `D8_7427-v6_r6.bin`.

## Use from repository root

Python 3.10+; no additional packages required for these contracts.

```sh
python firmware-contracts/test_contracts.py
python firmware-contracts/test_contracts.py --rom /path/to/D8_7427-v6_r6.bin
python firmware-contracts/replay_r6.py /path/to/D8_7427-v6_r6.bin
python firmware-contracts/build.py --rom /path/to/D8_7427-v6_r6.bin
python tests/audit/test_hc11_isa.py --matrix /tmp/isa-audit.json
```

```python
import sys
sys.path.insert(0, "firmware-contracts")
from contractlib import Contracts
c = Contracts(implementation="r6")
print(c.opcode("18CE"))                # encoded LDY immediate
print(c.region("$3062"))               # actual mapped window
print(c.register("$3062"))             # existing register/usage evidence
print(c.routine("iac.request"))        # R6-specific routine contract
print(c.accesses("$3062"))             # observed fixed operands in R6
print(c.allocation("$5803"))           # denied: unresolved ownership
```

## Interpretation and evidence boundaries

* ISA opcode legality/length/nominal timing comes from the existing manual-derived
  test oracle, not from which opcodes the emulator implements. CCR/operation
  descriptions and may-effects are architectural annotations, not a complete
  executable formal semantics. PC instruction advancement is implicit. D aliases
  A and B. Stack deltas are local instruction effects, not maximum stack depth.
  Variable/interrupt timing and exceptional semantics need separate validation.
* HAL physical region selection takes precedence over older simulator convenience
  profile ranges. A modeled register name, access mode, or width is not proof of
  electrical behavior. BMHM static usage is evidence for the board interface,
  not proof R6 executes identical transactions. R6 board bindings are kept in
  ABI to preserve the separation.
* ABI address strings are hexadecimal without a prefix. Region ends are
  inclusive; routine scan limits are exclusive. Static flow discovery rooted
  at R6 vectors and declared entries found 4,555 candidate instruction starts,
  43 fixed hardware operand addresses, five blocked candidate targets in the
  erased $5800 area, and five unresolved control sites. Roots and targets may
  overapproximate execution. Fixed data addresses are operand bases, not complete
  byte spans; indexed accesses and computed control remain unresolved.
  $3018 is a fixed operand with no matching HAL record, not an available register.
* R6 starts with the IAC request, stepper, adapter, board output/ASIC bridge and
  CPU setup, not all firmware modules. Local register/CCR may-effects are
  deliberately not promoted to calling conventions across calls. Stack bounds,
  interrupt context, physical I/O pin ownership and timing are incomplete.
  The $B2F8 -> $5803 extension path is excluded from dynamic replay by an explicit
  gate. No ROM, RAM or I/O resource is released merely because it looks unused.
  Hooks are analysis/simulation anchors only, never flashable patch grants.

## Verification at initial construction

* Existing manual-derived HC11 CPU conformance suite: 357 passing tests.
  This validates the existing core/oracle; it does not independently prove all
  new descriptions.
* New contract tests: five passing, including byte-exact regeneration against
  the supplied R6 image, exhaustive address-region/no-allocation checks, and
  ABI cross-reference checks.
* New R6 replay: 2,944 deterministic request cases and 2,944 real instruction
  stepper paths, 8,832 ordered $3062 writes matched against independent mask/order
  invariants. Synthetic CPU bus, not real hardware, interrupts, or a complete
  vehicle simulation.

## Next admission stages

1. Extend R6 routine and RAM ownership coverage to REF, fuel, EST/spark, ALDL,
   diagnostic and reset/ISR paths. Recover transitive may-effects, caller/exit
   conditions and indexed-address bounds.
2. Prove I/O ownership at physical pin/ASIC bit granularity (including shared
   masks, reset and interrupt behavior), and distinguish absence of evidence
   from confirmed unused capability.
3. Define module imports/exports, entry/continuation, clobbers, stack, timing and
   memory ownership; admit a replacement only with reference replay and explicit
   resource claims.
4. Add BMHM $31, native $0D/$0E and stock $D8 as separate ABI implementations
   sharing the same ISA and appropriate HAL. Do not conflate firmwares.
5. Add relocation and linking, verified ROM free-space consolidation and
   complete before/after differential execution before generating a flashable BIN.
