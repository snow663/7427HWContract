# CPU-first hardware trace — GM Black Box PCM

Revision 0, **endpoint inventory, not an as-wired schematic**. Target is the 1998 K1500 5.7L black-box investigation (service number reported in project as 16250279). Variant match, connector numbering and all physical connections need verification on the specimen. No changes to ROM or existing project analyses.

## Files

- [Harness register](harness_pins.csv): 120 cavities including unused/option-dependent ones; circuit IDs, colors and functions are family-reference assignments, not verified donor wiring.
- [Internal register](internal_endpoints.csv): 132 MCU, 44 flash, 90 development pads and 156 contacts representing both ends of the 78-contact interconnect.
- [Trace queue](trace_queue.csv): suggested test pairs and exploratory starting points, in priority order. No suggestion proves continuity.
- [Measurement ledger](measurements.csv): add only measured terminal pairs, resistance in both directions, measurement method and board state. Keep negative results.
- [Editable KiCad trace sheet](cpu_flash_endpoints.kicad_sch): CPU and flash reference pin symbols; intentionally separate named stubs. U1 = UCPU, U2 = UFLASH. Sheet uses three-digit pin labels for both, e.g. UFLASH_P011 = UFLASH:11 in CSV. The symbols are passive placeholders, not verified electrical characteristics.
- [Pin/net intent](endpoint_intent.json), [verification](checks.md), [local symbol library](Trace.kicad_sym), [library table](sym-lib-table).

## Method: start with the known CPU architecture

1. Register physical orientation with clear photos of both sides. CPU top-view pin 1 is at mid-side, not a corner; the existing [physical pin map](../schematics/MC68332_QFP132_pins.svg) is rotated to put pin 1 at the bottom. Use exactly the documented orientation. GM MCU compatibility with the standard MC68332 reference remains a hypothesis until measured. For the flash, confirm the package index before counting.
2. With PCM power, ignition and external test equipment disconnected, discharge supply capacitors and zero meter leads. Establish CPU VSS (pin 2 as first candidate) and VDD (pin 1) on the header. Establish measured ground and voltage domains, not guessed rail voltage. Trace CPU 54/55/56/58 (DSO/DSI/DSCLK/FREEZE), 68 (RESET), 69 (HALT), 57 (TSC; identification only). Do not connect an RP2350 or apply programming voltage until voltage and reset domains are established. Use a compatible level interface.
3. Trace CPU address/data bus to Intel flash: in x16 mode a candidate direct mapping is CPU ADDR1 to flash A0, ADDR18 to A17, DATA0 to DQ0, DATA15 to DQ15. CPU ADDR0 is a byte-select/address bit in this arrangement; do not assume it is wired to flash A0. Test the entire 34-pair candidate matrix; allow for nontrivial wiring, verify controls separately. Check BYTE#, CE#, OE#, WE#, RP#, VPP, both GND leads, and VCC.
4. Follow chip selects to the first physical device (including vias/resistors/buffers). Then follow bus data, acknowledge, strobes and interrupt lines. This can identify custom ASICs by their ROM-visible register roles without reading obscured markings.
5. Trace QSPI (CPU 43–49) and timing processor channels. Once the destination IC is located, trace from its other side to the harness or FPC. For analog inputs, identify filtering/protection and conditioner stages rather than assuming direct nets.
6. Trace the discrete power stages and six clamped packages last, walking from known injector connector cavities and IAC/solenoid endpoints back to the local control ASIC. Do not assume all clamped SIPs are output drivers or all tabbed devices are MOSFETs.

### What we already know from firmware, versus what we need to prove

| CPU reference endpoint | ROM-role evidence | Hardware test |
|---|---|---|
| 112 CSBOOT; 113 BR/CS0 | [Flash read/program apertures](../flash_access.md), 0x000000–0x07FFFF x16 | Locate gating/control path to flash; not necessarily direct CE/OE/WE |
| 119 FC1/CS4 | [Actuator command bank](../actuator_path.md), FF8000–FF87FF, e.g. FF80B6; 8-bit port | Find selected IC and upper data bus D15–D8, strobes and acknowledge |
| 121 ADDR19/CS6 | [VPW path](../vpw.md), FF9000–FF97FF; FF9000/1 status/data | Find 8-bit peripheral with upper data lines and IRQ candidate CPU 77; eventually trace transceiver to C4:11 |
| 115 BGACK/CS2 | Another select worth tracking | Determine destination from physical trace; do not assign package from proximity |
| 43–49 QSPI | [QSPI sensor mapping](../qspi_sensors.md): TPS, ECT, IAT, MAP, O2 values among known consumers | Find serial devices/select destinations, then trace conditioned analog front ends |
| 74 PF4/IRQ4, 75 PF3/IRQ3 | [Flash programming/control path](../flash_access.md) | Trace logic control circuitry, never drive VPP on a guess |
| TPU 3–6, 9–16, 129–132 | Timing I/O candidates | Follow individual pins to ASICs and signal conditioners |

**Pin-number correction:** CS6 on the reference MCU is pin 121, NOT 117 (VSS). Do not apply power/signals based on software port names alone.

## Connectors and coordinates

The service charts give blue C1 (32), red C2 (32), clear/gray C3 (32), black C4 (24). The same-year Suburban service archive has a C4 heading saying 32 but enumerates 24, while pickup and 1999 sources explicitly identify 24. Compare molded IDs and actual cavity count; the physical gray/white terminology in owner observations is not enough to assign C4 by color. The donor option-specific vehicle wiring diagram has not yet been independently recovered; 1998 pickup chart and same-year Vortec family service reference disagree on a few circuits. Those conflicts remain marked in CSV. All supplies, grounds and control directions need confirming before bench power.

Development header JDEV: A/B/C rows x 01..30. FPC ends JFPC_CPU and JFPC_IO: A/B/C x 01..26 each. These are placeholders, **not assigned spatial orientation**. On a registered photo, designate one end column 01, define A/B/C by board landmarks and use the same convention for future photos; do not assume facing mating connectors have matching orientation or pin IDs. Verify all actual end-to-end pairings; record continuity with the boards separated where possible. The interconnect may carry buses, conditioned signals, power, or even external nets; no assumption that raw external signals don't cross it.

## Physical observations to inventory

Owner photos suggest the CPU/flash board has Intel AB28F400BX (marking GM 16236995), a large QFP CPU, a Delco A7302G02/48406 QFP, 20566, other unidentified ICs and three clamped multilead packages. The red/blue board has Symbios Logic markings including 609-0390949 / 195053, SOIC marking tentatively 07195 / 17241D21, QFP marking D14 / S9730AH / 39207, knock module marking tentatively 16251879, and discrete tabbed devices. Photos establish population and markings only; exact device terminals and functions are pending. Assign unique component reference IDs on an annotated orientation photo before recording measurements to unknown packages.

## How to enter evidence

Use actual measured endpoints in measurements.csv, not candidate labels such as local_IC_or_FPC. Record direct low resistance in both directions compared with meter lead resistance, or record resistance/diode behavior, open, intermittent, or ambiguous. Don't merge clusters based on a continuity buzzer alone; parallel paths, common rails, resistors and protection junctions can mislead. A direct verified copper net can be named and propagated only after the physical pair is recorded. Nonzero series components need their own two separate nets. Track confirmed edges separately from software-derived hypotheses.

## Source references

- Motorola/NXP [MC68332 User's Manual](https://www.nxp.com/docs/en/user-guide/MC68332UM.pdf), package figure 3-2 and SIM tables; repository reference CSV is the specific pin-name basis.
- Intel [28F400BX application note](https://intel-vintage-developer.eu5.org/DESIGN/FLCOMP/APPLNOTS/29213001.PDF#page=15) and [28F400BX datasheet](https://www.buyicnow.com/files/datasheet/EEPROM/1081.pdf#page=7), PSOP package diagram; check exact suffix and top-view orientation.
- [1998 Suburban 4WD GM service connector end views](https://gm.saturn.team/Chevrolet/Chevy_Suburban___4WD/1998/5/4/636/30681), common family reference for circuit numbers.
- [1998–99 pickup connector charts](https://troubleshootmyvehicle.com/gm/4300-5000-5700/pcm-connector-pin-outs-1998-1999) (lists K1500 applicability), with [C4](https://troubleshootmyvehicle.com/gm/4300-5000-5700/pcm-connector-pin-outs-1998-1999?start=3). Cross-check all four sections and actual harness.
- [1999 Vortec connector end views](https://www.lt1swap.com/1999_vortec_5.7/pcm_connector_end_view.htm), secondary variant cross-reference only.
