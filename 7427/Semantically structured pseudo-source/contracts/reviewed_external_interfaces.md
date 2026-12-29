# External caller channels — resident-side contract

Derived from docs/analysis/FACTORY_EXTENSION_MEMORY_INTERFACE.md and FACTORY_JOINED_STATE_AND_OPTIONAL_BEHAVIOR.md. Existing caller channels, not supplied-code implementations.

| Site -> target | Admission / consumed effect | Continuation |
|---|---|---|
| 8C6A -> 1800 | 0086.6 plus local AFR admission; RAM024A result, not returned A | 8C6D |
| 93D4 -> 1803 | 0086.6; state effects; clear0038.6 after return | 93D7 |
| F5D3 -> 1806 | 0086.6; A overwritten F7 then store0F00 | F5D6 |
| 8EDF -> 1809 | 0086.6 plus governor admission; A/RAM0293 error; C=1 selects returned A to0299 | 8EE2 |
| F5E4 -> 180C | word1800=7E18 independent of enable; X=7E18, no scalar result | F5E7 |
| AB66 -> 180F | 0086.6; returned A coefficient passed to F550 | AB69 |
| A9E4 -> 1812 | 0086.6; RAM01FD command, not returned D | A9E7 |
| D029 -> 1815 | 0086.6; RAM01AE EGR, not returned A | D02C |
| FAA5 -> wordRAM038E | factory callback arm0001.0; X sampled FAA2, not bound to old pointer | indexed continuation to be reviewed |

Fixed JSR pushes return word. Unknown code may clobber RAM, registers, CCR, SP, hardware, mask state or not return. Ordinary absent-module domain requires nonmatching signature, enable clear after initialization, no supplied writer and no armed callback. Signature disappearance alone does not clear enable; ROM padding is not runtime evidence. Complete incoming machine-state traces and nine formal frontier reviews remain open.
