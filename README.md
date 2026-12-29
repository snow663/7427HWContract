# GM PCM hardware and firmware research

This repository consolidates four independent controller workstreams.
Architectural similarities support comparison and generic tool reuse;
they do not establish pin, register, firmware or electrical equivalence.

| Workstream | Directory | Scope |
|---|---|---|
| Native 7060 | [7060/](7060/README.md) | GM 16147060 firmware and PCB reconstruction |
| Native 7427 | [7427/](7427/README.md) | GM 16197427 factory reconstruction, replacement firmware, calibration, simulation, and hardware evidence |
| 7060–7427 hybrid | [7060-7427-hybrid/](7060-7427-hybrid/README.md) | $D8 port to 7427, comparative evidence, and cross-target analysis tools |
| Black Box | [blackbox/](blackbox/README.md) | Black Box controller firmware/disassembly and PCB evidence |

## Start here

- [Native 7427 working state](7427/docs/WORKING_STATE.md)
- [Native 7060 KiCad master](7060/kicad/README.md)
- [Hybrid memory architecture comparison](7060-7427-hybrid/docs/investigations/7060_7427_MEMORY_GUIDE.md)
- [ROMFlow Studio](7060-7427-hybrid/ROMFlow_Studio/README.md)

The root contains only repository-wide instructions, the entry-point index,
Git ignore rules and GitHub Actions infrastructure. Run native 7427 build and
verification commands **from `7427/`** so their existing target-local paths
and evidence records remain meaningful. Use the other targets' own entry points
and tool instructions. Historical commit-pinned links and prior recorded
repository-relative paths retain their provenance; do not rewrite them as
new evidence.

See [AGENTS.md](AGENTS.md) for repository-wide scope and isolation rules.
