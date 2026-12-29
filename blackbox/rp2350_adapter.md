# RP2350 bench VPW adapter — proposed hardware and software plan

Owner inventory and constraints: RP2350 board and LM317 regulators on hand. The dedicated adapter is **bench-only**; the GT60 remains available for vehicle diagnostics. Start with wired USB and the existing PCM bench supply. The physical PCM, board pinout, components and new adapter have not been tested. The circuits below are candidate designs, not a qualified schematic.

**Schematic revision 0.1:** [printable circuit, KiCad source, BOM and verification](schematics/README.md). The schematic is the build candidate for the preferred LM317 option: it adds a discrete Q3/R3 current limiter, uses R1 = 118 Ω and R2 = 620 Ω, 22 Ω output resistance, and powers the LM393 from the fused bench rail. The alternatives and previously proposed values below remain as design history; follow the revision-specific schematic and bring-up tests for construction.

## Architecture and software references

```text
PC running PCM Hammer
  <-> USB CDC on RP2350
  <-> command / packet buffering / CRC and error handling
  <-> PIO TX and RX, DMA for sustained long frames
  <-> high-side active-high driver + protected comparator
  <-> VPW single wire and common signal ground
```

RP2350 provides 12 PIO state machines, 520 KB SRAM, native USB and two 150 MHz cores; the PIO can perform deterministic pulse generation and capture independently of USB service. Two cores are optional, not necessary. GP2 TX and GP3 RX are suggested assignments only; check the actual RP2350 board. [RP2350 data sheet](https://datasheets.raspberrypi.com/rp2350/rp2350-datasheet.pdf).

| Reference | What is useful | Evidence limit |
|---|---|---|
| [endjuser/rp2040-vpw](https://github.com/endjuser/rp2040-vpw) | PIO 1x and 4x VPW, CRC, USB serial, congestion detection | Author reports diagnostic/bench operation with MC33390; no confirmed PCM flashing. Source [TX](https://github.com/endjuser/rp2040-vpw/blob/main/vpw_send.ino) limits normal packets to 255 bytes and uses an 8-bit length prefix in the PIO stream. Review licensing before reusing code; no explicit license file was found. |
| [AllPro 4x firmware](https://github.com/antuspcm/allpro/tree/4xj1850) | PCM Hammer-compatible approach, 4x and extended programming packets | [Developer reported 0411 reading and writing](https://hackaday.com/2016/03/27/open-source-obd-ii-adapter/#comments); not confirmation for this Black Box. [Hardware reference](https://www.elektormagazine.com/labs/open-source-elm327-obd-adapter-1-1-1-1). |
| [Garner discrete transmitter](https://github.com/garnerm91/J1850VPW-Transceiver/blob/main/J1850%20Transceiver.pdf) | Working bench circuit reference, Zener-buffered supply, shaped PNP output and comparator | Not a qualification for Black Box flashing. [STM32 implementation](https://github.com/garnerm91/J1850VPW_USB/blob/main/Core/Inc/j1850vpw.h) currently limits frames to 12 bytes. |
| [OpenDIAG](https://github.com/maximus64/opendiag-firmware) | Additional hardware timing and J2534 transport reference | Its current VPW implementation is [1x only](https://github.com/maximus64/opendiag-firmware/blob/main/main/bus/j1850/j1850_vpw.h), standard-length frames. |

Implement a verified PCM Hammer-supported host transport or a native adapter backend; do not assume that an ELM-like interface is automatically suitable for programming. In particular, PCM Hammer's [README](https://github.com/PcmHammer/PcmHammer#hardware) warns of Black Box soft bricks when slow adapters miss write acknowledgments. Provide robust framing, large packets, uninterrupted capture, timeouts and response retention; test at 1x first, then 4x if needed. Preserve the existing 7427/7060 work separately.

## Power and ground: start with the parts on hand

USB supplies the RP2350 board and its 3.3 V logic. If exposed, USB VBUS (nominal 5 V) can power the comparator. Bond bench supply negative, PCM signal ground, comparator ground and RP2350 ground at a suitable common point. Do not tie +12 V, the VPW rail, USB VBUS or RP2350 3.3 V power outputs together. The PCM retains its own stable 12–14 V bench supply; USB does not power the PCM.

### A. LM317 regulator (preferred initial bench trial, owner has parts)

Feed the LM317 from the regulated PCM bench supply. Connect R1 from OUT to ADJ, R2 from ADJ to GND. R1 = 120 ohms, R2 = 620 ohms gives approximately 7.74 V at nominal 1.25 V reference and 50 µA ADJ current. R1 supplies about 10.4 mA minimum-divider load (check the particular LM317 variant and tolerance). If only 240 ohms is available, 1.2 kΩ gives about 7.56 V typical, but check minimum required load separately. Add bypass capacitors per the exact regulator datasheet (e.g. 100 nF near input, 1 µF at output); verify output with a meter before attaching the bus. [TI LM317 data sheet](https://www.ti.com/lit/ds/symlink/lm317.pdf).

The 12–14 V input provides the necessary nominal headroom; a USB-derived doubler may not provide the LM317's full specified headroom under load. A conventional LM317's internal current limiting is not a low-current VPW output limit. Do not rely on it alone for bus faults. Use a separately current-limited output rail (initial setting roughly 50–60 mA including gate-drive and regulator-load overhead, adjust after measuring) and 33 Ω output series resistance; consider an electronic low-current limit if the regulator is fed from the PCM's high-current supply. The resistor must tolerate the worst fault power (nominal 7.7 V/33 Ω ≈233 mA and 1.8 W without the low-current limiter).

### B. Minimal Zener shunt supply from 12–14 V

```text
+12 V bench -- 120 ohms --+-- regulated ~7.5 V rail --> TX high-side switch
                          |
                     7.5 V Zener (cathode at rail)
                          |
                         GND
```

Use a 1 W Zener and 2 W or larger (3 W gives more continuous-fault margin) series resistor, optionally 100 nF local bypass. At 12 V, resistor supplies 37.5 mA and no-load Zener dissipates ~0.281 W; at 14 V, 54.2 mA and ~0.406 W. The 315 Ω worst-reference network draws ~23 mA at 7.2 V; a 1 kΩ gate pull-up consumes ~7.5 mA while transmitting. Remaining shunt current is ~7 mA at 12 V under this nominal load, so verify Zener regulation, input variation, and actual current before adopting it. Resistance limits sustained supply current to roughly 100 mA at 12 V or 117 mA at 14 V for a short, not including stored capacitor energy. Do not describe it as a precision constant-current limiter.

The binary driver must disconnect the supply when passive; a Zener and blocking diode hardwired to the bus alone would hold the bus active. A Schottky after the switch leaves ~7.1–7.3 V nominal before any series resistor and wiring drop. Check the full 6.25–8.0 V active range under load.

A second 5.1 V shunt (680 Ω from 12 V, 1/2 W resistor, appropriately rated Zener) can supply a light comparator load if necessary, but USB VBUS or the comparator's own wide supply range makes this redundant. Never power the RP2350 from a low-current shunt circuit.

### C. USB-only charge-pump supply (preferred self-contained future option)

```text
USB VBUS 5 V --> voltage doubler (~9–10 V no/light load)
              --> regulation/clamp to suitable VPW rail
              --> high-side TX + blocking diode --> PCM bus
USB/Pico GND ------------------------------------> PCM signal ground
```

This eliminates the external positive-power connection to the programmer, not the PCM's separate supply. A discrete doubler can use a continuous independent PWM/PIO oscillator, a suitably rated push-pull current buffer (not an RP2350 GPIO directly), two Schottky diodes, flying and reservoir capacitors, and regulation. The oscillator must run independently of the VPW waveform; do not use message pulses to recharge the supply. Verify switched-capacitor losses, ripple, output voltage under sustained load, startup, short-fault behavior and total USB current.

| Load at 7.5 V | Current |
|---|---:|
| 1500 Ω | 5 mA |
| 1000 Ω | 7.5 mA |
| 500 Ω | 15 mA |
| 315 Ω | 23.8 mA |

Allow additional current for gate bias, rail regulation and conversion loss. [MAX1683](https://www.analog.com/en/products/max1683.html) is a candidate doubler (manufacturer states up to 45 mA; that is not a guaranteed output voltage at this loading). [TC1240A](https://www.microchip.com/en-us/product/TC1240A) is another candidate. A conventional LM317 after a nominal 10 V doubler may drop out at the needed current; consider a suitable low-dropout regulator or a properly budgeted shunt. Set voltage and reserve current based on measured performance, not no-load voltage alone. A [MAX232](https://www.ti.com/lit/ds/symlink/max232.pdf) RS-232 driver is bipolar and characterized into 3 kΩ; it is not a direct VPW transmitter.

## TX switch and adjustable signal shaping

Starting components (adjust for spare-part inventory):
- Q1 P-channel MOSFET such as AO3401A, source to VPW supply, drain toward blocking Schottky then bus series resistor. Check VGS maximum and rated drain current. [AO3401A data sheet](https://aosmd.com/res/data_sheets/AO3401A.pdf).
- 2N3904 or 2N2222 NPN emitter to GND, base via 2.2 kΩ from RP2350 TX; 100 kΩ base-to-GND to keep it off during reset.
- NPN collector pull-up 1 kΩ to VPW supply; 330 Ω gate resistor between collector and Q1 gate. Thus GPIO high drives active high; GPIO low/high-impedance releases bus. Blocking diode such as 1N5819 oriented to conduct only toward the bus. Use 33 Ω series output resistor if the supply/load budget permits, check fault power.
- Optional 220 pF, 470 pF, 1 nF gate-to-source capacitor on jumpers. Start without added capacitance, then tune edges for 1x by measurement. Try no added capacitor for 4x, subject to measured timing. Intrinsic MOSFET capacitance, output load and its pull-down determine actual edges. The TX never actively drives low.
- A PNP transistor is a valid substitution only with appropriately calculated base-current limiting and an off-state pull-up; verify drive and saturation/storage delay.

## RX comparator and logic conversion

Use an LM393/LM2903 (verify exact device). Power it from USB VBUS (5 V nominal) for the USB-only option, or from regulated bench 12 V if desired; its open-collector output pulls up to RP2350 3.3 V independently of comparator supply. [TI comparator data sheet](https://www.ti.com/lit/ds/symlink/lm393.pdf). Add 100 nF bypass.

- 10 kΩ from bus to non-inverting input, 10 kΩ from that input to GND.
- 6.8 kΩ top / 10 kΩ bottom divider from RP2350 3.3 V to GND establishes ~1.964 V reference at inverting input.
- 150 kΩ feedback from output to non-inverting input; 2.2 kΩ output pull-up to RP2350 3.3 V.
- Ideal nominal bus thresholds are ~4.06 V rising and ~3.84 V falling, hysteresis ~0.22 V. Use measured rail/resistor tolerances, output saturation and propagation delay to confirm recognition of the specified 3.5 V passive and 4.25 V active limits.
- Include input clamps/current limiting appropriate to the powered and unpowered cases; supply clamping can backfeed USB. Do not connect VPW directly to MCU GPIO.
- Do not use the classic LM393 at 3.3 V supply when comparing near 1.95 V; the common-mode range is insufficient.

## Bench qualification before flashing

1. Verify supply rails, no unexpected output at reset, off-state isolation, current consumption/limit. Test shorts with the PCM disconnected and a safe fixture.
2. Use a 1.5 kΩ dummy load and optionally 3.3 nF as a representative 1x load, then compare with the actual PCM bus load with power off. Do not blindly add that load to the real PCM.
3. Use a scope to verify active and passive levels, rise/fall times, 64/128/200 µs pulse timing, echoed receive timing, and ripple. Validate min/max practical loads and both edge thresholds. Only then consider 16/32/50 µs 4x.
4. Test read-only identity requests, CRC, arbitration/retry, USB packet delivery and maximum frame sizes. Verify a complete repeatable read and matching backups before non-destructive test writes; do not attempt real programming until all stages and a recovery route are established.

Next: breadboard the LM317 and comparator path using the owner's parts; keep charge-pump variant as a separate design option. See [VPW electrical review](vpw_transceiver.md) and [programming workflow](programming.md).
