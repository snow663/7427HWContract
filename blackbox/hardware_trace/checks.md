# Endpoint sheet verification (revision 0)

KiCad 10.0.8: schematic opens for native XML netlist export and SVG export. Intent was prepared separately with unique singleton net names for every CPU/flash pin. Skill compare_netlists.py: PASS — exact pin groups and names for 176 terminals. There are no joined pin pairs in this revision. A rendered A3 SVG was visually checked; CPU and flash symbols and all endpoint labels fit the sheet with no observed unintended overlaps.

ERC: 0 errors, 178 warnings. 176 isolated-pin-label warnings are intentional because the sheet is an endpoint register, not wired circuitry. Two library discovery warnings occur when CLI loads this standalone file without project symbol table resolution; Trace.kicad_sym and sym-lib-table are included and symbols embedded. The sheet uses passive pin types solely for capture, not accurate electrical-design validation. A passing endpoint check does not validate PCB connectivity.

CSV inventory: 120 harness cavities, 422 internal endpoint rows (176 IC pins, 90 header, 156 FPC), 84 candidate tests; measurements.csv has no entries (no instrument results provided). Physical hardware status: unverified; no nets claimed.
