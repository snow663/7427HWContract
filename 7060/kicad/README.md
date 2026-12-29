# GM 16147060 / 7060 PCB reverse-engineering schematic
Revision 0.1 — harness boundary, 2026-12-29.

This is a separate 7060 physical-board investigation, not evidence of 7427 pin equivalence or a change to the stock 7427/BMHM contract.

## Open
Extract all files into the same directory. Open `7060.kicad_pro` in KiCad or
`7060.kicad_sch` in Eeschema. The supplied symbol library and sym-lib-table
keep the two multi-unit connectors editable. The native schematic also
embeds the current symbol definitions. No PCB footprint is assigned.
`7060_harness.pdf` is the as-exported master sheet.

## Physical connector / schematic mapping
| Physical connector | Schematic reference | Unit | Cavity set |
|---|---|---|---|
| 24-way A/B | J1 | A | A1–A12 |
| 24-way A/B | J1 | B | B1–B12 |
| 32-way C/D | J2 | A | C1–C16 |
| 32-way C/D | J2 | B | D1–D16 |

The row letters are actual harness cavity IDs, not KiCad unit letters.
The master is a logical circuit schematic; it is not a connector face drawing.
Verify molded cavity marks on the actual hardware before probing.

## Evidence
Primary source: GM ST-336-93, 1993 Light Duty Truck Fuel and Emissions
manual, Section 3E, 91 PCM6 with 4L80E, figures 3E-22 through 3E-25
(printed pp. 3E-91 through 3E-94, PDF pp. 618–621).
Reference document: 1993_ST-336-93_GM_ST_CK_P_G_ML_LIGHT_DUTY_TRUCK_FUEL_AND_EMISSIONS_MANUAL.pdf.

Secondary application cross-check: 1992 K2500 7.4L / 4L80E service
information:
https://charm.li/Chevrolet/1992/K%202500%20Truck%204WD%20V8-454%207.4L/Repair%20and%20Diagnosis/Relays%20and%20Modules/Relays%20and%20Modules%20-%20Powertrain%20Management/Relays%20and%20Modules%20-%20Computers%20and%20Control%20Systems/Engine%20Control%20Module/Diagrams/With%204L80E%20Automatic%20Transmission/
A6 is designated unused in the 1993 chart; the 1992 application chart
identifies EAC for certain 7.4L applications below 8500 GVW. A6 remains UNKNOWN.
Wire colors in the CSV are service-document colors, not observations of
this particular harness. The service manual identifies harness functions;
it does not establish the internal topology of the specific PCB.

## State
56 cavities, 46 factory-assigned functions, 10 unassigned in the 1993 table.
All 56 PCB routes untraced. The connector pins are set passive for ERC
because the actual board implementation has not been identified. The power
and ground names are separate even if later continuity establishes a common
node. UNKNOWN means internal electrical function/population unverified, NOT
an intentional no-connect. No internal components, rails, or links guessed.

## Tracking
- `7060_connector_register.csv`: fixed cavity ID, factory function, circuit
  number, wire color, role, net, evidence, and open trace/destination fields.
- `component_register.csv`: add reference, marking, package, count, pin-1
  orientation, board location, datasheet, and identification status.
- `trace_register.csv`: one observed electrical relationship per row; enter
  endpoints exactly as component refs and pads/pins, measured resistance
  (in both directions if applicable), method and evidence. Keep direct
  continuity distinct from paths through resistors, diodes, and semiconductor
  junctions. Do not merge nets until the evidence supports shared copper.
- `intent.json` is the independent expected pin-to-net assignment.
- `actual.xml` is the KiCad export (local source path normalized), and `aliases.json` records the root-sheet
  slash prefix that KiCad adds to local net names.
- `connectivity_audit.txt` and `erc.txt` record the baseline test.

## Next revision
Photograph board front and back with consistent edge orientation and a
readable pin-1 index for each IC and both ends of the MEMCAL socket. Record the
service number and PCB revision. Then add exact physical IC/socket symbols
without guessing pin functions. Assign U1, U2, etc. by observed placement
and J3 to the MEMCAL socket once its cavity count and numbering are observed.
Trace unpowered with the MEMCAL removed where appropriate; document
measurement method and do not treat a continuity beep through a semiconductor
as proof of a copper short. Assign R/C/D/Q/L designators as passives and
discretes are located. Keep the same cavity net names; add explicit wires
or matching labels only for verified PCB continuity.

## Verification
KiCad 10.0.8 parsed the schematic, exported the XML netlist and rendered the
PDF. XML comparison: 56/56 exact terminal memberships and net names (with
root-sheet prefix aliases). ERC: 0 errors, 56 expected isolated-pin-label
warnings, one for each intentionally untraced connector terminal.
No warnings are suppressed. Visual inspection confirms separate labels,
readable cavity symbols, with blank central working area. Not a complete
circuit or a fabrication/bench-power authorization.
