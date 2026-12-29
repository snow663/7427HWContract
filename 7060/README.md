# GM 16147060 — native 7060 investigation

This is the controller-specific workstream within the combined 7427/7060
research repository. The 7060 and 7427 have comparable architecture but
different implementations; findings do not cross controller boundaries
without independent verification.

## Workstream boundaries

| Area | Location | Scope |
|---|---|---|
| Native 7060 | `7060/` | GM 16147060 stock firmware and board hardware |
| Native 7427 | [`7427/`](../7427/README.md) | GM 16197427, stock BMHM / $31, target hardware |
| 7060-to-7427 port | [`7060-7427-hybrid/`](../7060-7427-hybrid/README.md) | Adapted $D8 firmware on 7427 hardware |

## 7060 layout

| Path | Purpose | State |
|---|---|---|
| [`kicad/`](kicad/README.md) | Physical PCB schematic, symbols, pin/trace/component registers and electrical audit | Established — revision 0.1 |
| `firmware/` | Native 7060 reconstruction and replacement code | Planned |
| `maps/` | ROM/CPU/ASIC/register/address mappings | Planned |
| `evidence/` | Controller-specific source identities and physical observations | Planned |
| `definitions/` | Native calibration and ALDL definitions | Planned |
| `tests/` | Native ROM, algorithm, and hardware validation | Planned |

Planned paths describe intended separation; they do not claim existing
files or finished work. The existing [historical 7060 repository](https://github.com/snow663/7060HWContract)
remains a provenance source; its contents have not yet been migrated. Import
only explicitly selected artifacts with source commit/path and ROM hashes
where applicable. Verify redistribution and avoid exposing private or
non-redistributable source material.

## Current checkpoint

- 7060 KiCad harness boundary v0.1: 56 cavities on the A/B and C/D plugs.
- Factory service-document function labels: 46 assigned, 10 unassigned.
- PCB traces confirmed: 0/56. No inferred internal circuit connections.
- Next hardware step: inventory actual ICs and MEMCAL socket, document board
  revision and orientation, then trace individual connections.
- Native firmware: retain historical evidence and transfer it as a dedicated
  target-specific work package; do not replace the existing 7427 source.

## Evidence and sharing rules

Every claim must identify target hardware and firmware/image identity as
applicable. Keep separate component designators, PCB nets, connector
assignments, register maps, vector bindings, I/O ownership, image checksums
and hardware test results. Compare corresponding mechanisms with explicit
source and target evidence. Shared architecture does not establish electrical
pin equivalence, register address equivalence, or algorithm equivalence.
Reuse generic tools only when target-specific inputs and adapters remain
separate. Preserve the original factory equivalence and validation standards
of each workstream.
