# RP2350 / J1850 VPW bench transceiver — rev 0.1

**Proposed prototype; not a proven hardware implementation.** This is the buildable schematic candidate for the Black Box PCM bench adapter. It supersedes the earlier candidate component values in [the adapter plan](../rp2350_adapter.md) for this particular revision. No PCM firmware or calibration is changed.

- [Printable A3 PDF](RP2350_VPW_Bench.pdf)
- [Editable KiCad schematic](RP2350_VPW_Bench.kicad_sch)
- [BOM](BOM.csv), [pin-net intent](intent.json), [native netlist](actual.xml), [ERC](erc.txt)
- [Geometry check](geometry_check.txt), [netlist comparison](netlist_check.txt)

## Wiring and exact parts

| Connector | Pin | Connection |
|---|---:|---|
| J1 | 1 | Clean current-limited bench supply, 12–14 V |
| J1 | 2 | Bench supply negative / common ground |
| J2 | 1 | RP2350 board GND |
| J2 | 2 | RP2350 board regulated 3.3 V **output**, not USB VBUS |
| J2 | 3 | GP2 (TX, active high) |
| J2 | 4 | GP3 (RX, active high) |
| J3 | 1 | PCM J1850 VPW signal; OBD-II pin 2 if using a DLC |
| J3 | 2 | PCM signal ground / common ground |

The J2 numbers are assignments for the adapter's connector, not Pico header or
bare RP2350 package pin numbers; verify actual board markings. The PCM receives
its own separate fused power and ignition supply as required by its harness;
J3 only contains bus and ground. USB powers the RP2350. Connect common grounds
with power off. Do not connect 12 V or the 7.85 V rail to any RP2350 pin.

| Part | Physical pin numbers (verify markings/datasheet for salvaged parts) |
|---|---|
| LM317T, TO-220 U1 | 1 ADJ, 2 OUT (also metal tab), 3 IN |
| AO3401A, SOT-23 Q1 | 1 gate, 2 source, 3 drain |
| onsemi 2N3904, TO-92 Q2 | 1 emitter, 2 base, 3 collector |
| onsemi 2N3906, TO-92 Q3 | 1 emitter, 2 base, 3 collector |
| LM393P, DIP-8 U2 | 1 OUT1, 2 IN1−, 3 IN1+, 4 GND, 5 IN2+, 6 IN2−, 7 OUT2, 8 VCC |
| 1N5819 D1/D2 | pin 1 banded cathode, pin 2 anode |

Use 1% resistors where designated; 1/4 W is sufficient for ordinary resistors,
R3 is 1 W and R8 is 2 W. Use capacitors rated at least 25 V, and a 125 mA
fast-acting fuse in the adapter supply branch separate from PCM power.
C3 is **DNP (do not populate)** initially; reserve pads/leads for experiments.
Use a breakout for Q1 if breadboarding. Connector footprints are suggestions,
not a completed PCB layout. Keep signal/ground leads short, place C1/C2 close
to U1 and C4 at U2. Isolate the LM317 tab from grounded metal.

## Why these values

**Power.** U1 voltage is approximately
1.25 × (1 + 620/118) + 50 µA × 620 = 7.85 V nominal. R1 establishes
~10.6 mA divider load (118 Ω rather than 120 Ω for minimum-load margin with
legacy 10 mA LM317 variants). Measure the real rail at both supply extremes
and trim/select R2 if needed; aim for 7.75–7.9 V, and do not allow excessive
bus voltage. Reference/ADJ current tolerances make the actual voltage variable.

**TX.** Q2 pulls down Q1's gate through R5 when GP2 goes high. R4 restores the
gate to the rail when Q2 releases; R7 forces Q2 off during GPIO high impedance.
Q1 supplies bus current via D1 and R8; the diode blocks positive bus voltage
from feeding the regulator. Q3 senses the voltage across R3 and pulls Q1's gate
toward the source/rail when its VBE is reached. Approximate nominal limiter
threshold 0.55–0.70 V / 15 Ω = 37–47 mA; this is an analog, temperature- and
device-dependent estimate, not a precise constant-current guarantee.
With a 315 Ω reference load, 0.3 V diode drop, and negligible Q1 on-resistance:
(7.85 − 0.30) × 315/(315 + 15 + 22) = 6.76 V nominal, ~21.5 mA.
With 1.5 kΩ the same model yields ~7.37 V. Check actual diode Vf, wiring,
rail sag and bus loading. If Q3 does not limit, the 37 Ω combined resistance
alone could permit ~200 mA into a short; do not rely on the fuse to protect
Q1 from a fast fault. Test limiter stability, output current, and Q1 thermal
behavior only on a current-limited dummy-load fixture. Do not hold the line
shorted. The MOSFET's linear-region safe-operating area must be checked.
The driver releases the line, rather than forcing it low.

**RX.** Comparator U2 runs from the fused 12–14 V bench feed so its inputs have
common-mode headroom. No 5 V regulator is needed. The output is open collector,
pulled up only to RP2350's 3.3 V by R14. R9 and R10 halve the voltage; R11
provides positive feedback. R12 and R13 generate 1.964 V nominal. Ignoring
offset and saturation and approximating VOH = 3.3 V, VOL = 0 V, the bus
threshold is Vref(2 + R9/R11) − Vout(R9/R11); thus nominal rising ~4.06 V,
falling ~3.84 V. Confirm on the real parts; a classic LM393's propagation
delay may matter at 4x. D2 limits negative excursions; the input divider and
bench supply provide adequate nominal input headroom for a healthy 0–8 V bus.
There is no comprehensive vehicle transient, reverse-polarity, or power-off
backfeed qualification. Never use this board in the vehicle.

## Bench bring-up

1. Disconnect PCM and J3. Use a current-limited supply (start around 60 mA
   for this adapter branch only). Verify J1 polarity, continuity, all grounds,
   U1 pinout and regulated rail at 12 and 14 V. Confirm 3.3 V supply.
2. GP2 low/high-impedance: check that Q1 is off. With a 1.5 kΩ dummy load to
   ground, raise GP2 and verify the active level and GP3 high, then release;
   verify GP3 low. No external load means the passive bus may float.
3. Exercise dummy loads (1.5 kΩ, 500 Ω, 315 Ω) and a representative cable/bus
   capacitance (e.g. 3.3 nF). Verify the active voltage remains in 6.25–8 V
   and passive below 3.5 V; monitor limiter behavior with reduced test
   resistances and strictly current-limited power. Do not hard-short the PCM.
4. Scope 64, 128, 200 µs active/passive pulses and the RX echo. Confirm receive
   switching thresholds by slowly sweeping an independent dummy bus source
   with TX released, then confirm actual edge delay. C3 may help slow gate
   transitions but cannot independently control the passive-edge slope,
   which depends on load and capacitance. Tune with a scope before assuming
   physical-layer compliance. Do not simply install a large gate capacitor:
   4x is substantially faster. Verify 16/32/50 µs separately before 4x use.
5. Test at reset and both power-up/down sequences on the dummy fixture.
   Verify RX stays within RP2350 limits; only attach J3 when both units are
   properly powered and the signal grounds are bonded.
6. When hardware passes, start with harmless read-only communication at 1x.
   Validate CRC, arbitration (monitor RX while TX), message lengths, rate
   switching, sustained throughput and repeatable full reads. Do not erase or
   write until all physical and software prerequisites and recovery are proven.

## Design evidence and audit scope

- [TI LM317](https://www.ti.com/lit/ds/symlink/lm317.pdf)
- [AOS AO3401A](https://aosmd.com/res/data_sheets/AO3401A.pdf)
- [onsemi 2N3904](https://www.onsemi.com/pdf/datasheet/2n3904-d.pdf),
  [2N3906](https://www.onsemi.com/pdf/datasheet/2n3906-d.pdf)
- [TI LM393](https://www.ti.com/lit/ds/symlink/lm393.pdf)
- [RP2350 data sheet](https://datasheets.raspberrypi.com/rp2350/rp2350-datasheet.pdf)
- [Earlier electrical investigation](../vpw_transceiver.md)

KiCad 10.0.8 successfully exported the native schematic and PDF. Independently
authored pin-net intent was compared to the native XML netlist: exact match for
70 physical pins including the marked NC at U2 pin 7; 17 connected nets.
Geometry check passed for 32 reference designators including three virtual
PWR_FLAG symbols. KiCad ERC reported zero errors and zero warnings with
standard libraries installed. The PDF was inspected after rendering.
These checks establish connectivity, not analog performance or SAE compliance.
No SPICE simulation, hardware measurements, PCB layout, or PCM flash trial
has been performed.

## CPU reference package pinouts

The owner reported a centered pin-1 index. Two opposite lead rows of the subsequent board photograph were independently counted at 33 leads each, consistent with the 132-pin QFP package. Use the [132-pin reference diagram](MC68332_QFP132_pinout.svg) and [pin table](MC68332_QFP132_pins.csv) for the next continuity checks. The drawing is oriented with the pin-1 index at bottom center as in the photograph. In the standard MC68332, QSPI pins are 43–49; start with 43–46. The [144-pin drawing](MC68332_QFP144_pinout.svg) is retained only as a generic comparison, not the physical target. The exact GM CPU pin functions and select wiring still require continuity and passive measurements. Source: [Motorola MC68332 User's Manual, Figure 3-2](https://www.nxp.com/docs/en/user-guide/MC68332UM.pdf#page=28).
