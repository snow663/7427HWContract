# Discrete J1850 VPW interface review

This is a design review, not a qualified schematic or physical validation. Begin with a current-limited bench fixture and read-only messages. Do not attach an unqualified prototype to an operational vehicle network.

## Electrical and timing reference

SAE J1850 MAY2001, tables 5 and 6, defines these VPW limits (1x):

| Parameter | Limit / nominal |
|---|---|
| TX active | 6.25–8.0 V |
| TX passive | 0–1.5 V |
| RX guaranteed recognition | low ≤3.5 V; high ≥4.25 V |
| Signal transition time | maximum 18 µs |
| Network resistance | 315–1575 ohms |
| Network capacitance | 2470–16544 pF; RC ≤5.2 µs |

The receiver limits are not prescribed exact switching thresholds. The bus is active high, wired-OR, normally passive via distributed loading. A transmitter releases the bus when passive. OBD-II pin 2 carries VPW; pin 5 is signal ground. A bench PCM alone may lack the intended complete network load; measure before adding any termination. A primary load of 1.5 kΩ/3.3 nF and secondary load of 10.6 kΩ/470 pF are example network arrangements, not a universal termination to append. Off-vehicle diagnostic equipment should minimize loading (at least 10.6 kΩ, at most 500 pF per J1850 reference).

| Symbol | Nominal µs at 1x | TX µs | RX µs |
|---|---:|---:|---:|
| Short active = 1, short passive = 0 | 64 | 49–79 | >34–96 |
| Long active = 0, long passive = 1 | 128 | 112–145 | >96–163 |
| SOF active / EOD passive | 200 | 182–218 | >163–239 |
| EOF passive | 280 | ≥261 | >239 |
| IFS passive | 300 | ≥280 | >280 |

Arbitration is non-destructive: observe RX pulse durations relative to intended symbols; logical 0 dominates logical 1. Do not declare arbitration lost simply because RX remains active at the instant of releasing TX; allow for physical edge propagation. A losing node relinquishes TX and receives the winning frame. Use hardware capture and compare, not asynchronous UART. One-microsecond resolution is reasonable for 1x. Include CRC-8 (polynomial 0x1D, init FF, final XOR FF), frame-ending/IFR handling, arbitration, timeouts and buffering. GM's extended upload frames exceed the classic J1850 12-byte frame size; the host/adapter must be tested for longer PCM Hammer messages.

GM optional 4x VPW uses nominal 16/32/50 µs pulses instead of 64/128/200 µs. This is not the two-wire SAE J1850 PWM protocol. MC33390 explicitly changes its waveshaping for 4x. The same slow 1x RC cannot simply be assumed to work in 4x. Use a faster timer, evaluate both edge delays, comparator response and line loading, and test 4x separately.

## Transmitter

High-side PNP or P-channel MOSFET driven through an NPN level shifter is a workable topology. A PNP requires a **series base current-limiting resistor** in addition to its base-emitter pull-up; directly grounding the base through an NPN is invalid. For a MOSFET ensure safe VGS, default-off behavior, and suitable current/voltage ratings. A correctly oriented output blocking diode can interrupt reverse current into the local supply but is not complete short-to-battery protection; silicon and Schottky forward voltages differ with current and temperature.

An 8 V regulator from a stable bench supply is reasonable. LM7808 or LM317 headroom is a concern under cranking. For vehicle use, reverse battery, load dump, jump-start, and rail clamp voltage/energy must be designed and tested; a nominal 24–36 V TVS alone does not establish protection.

A 33–47 Ω output series resistor is not a true current limiter. With 7.3 V ahead of it and a ground fault, initial current would be about 221–155 mA and resistor dissipation about 1.61–1.13 W. Conversely, 7.3 V through 47 Ω into the minimum specified 315 Ω load leaves only 6.35 V at the bus, barely above the active minimum. Include actual driver and diode drops/tolerances. PTC resettable fuses respond thermally, not as fast electronic current limiting. Select a properly protected output stage with controlled fault current, safe dissipation and fail-safe off behavior.

The quoted 2.2–3 kΩ and 470–680 pF yield RC ≈1.0–2.0 µs, or ideal linear 10–90% transition ≈2.3–4.5 µs, not a guaranteed 10 µs. A PNP base and FET gate are nonlinear and turn-off may involve another resistance. Tune by scope across measured realistic loads, staying within the appropriate transition constraints. A 7 µs minimum has not been established in the cited standard.

## Receiver

Use a protected comparator with an open-collector output pulled up to MCU logic. A 10k/10k divider scales bus thresholds to 1.75 and 2.125 V, but its own 20 kΩ load must be counted. A classic LM393 on 3.3 V does not guarantee its input common-mode range around a 1.95 V reference; instead power from a suitable protected rail and pull its output to 3.3 V, or choose a comparator specified for the intended common-mode range. Check both input limits and recovery, negative spikes, positive transients and unpowered input behavior. Clamps to a supply can inject current into/back-power that supply and need a defined energy path.

For ideal equal 10 kΩ input resistors, reference 1.95 V, positive feedback Rf and output voltage Vout, nodal analysis gives bus trip voltage = 2 × Vref + (10k/Rf) × (Vref − Vout). With a 0–3.3 V comparator output, 100 kΩ yields 4.095 V rising, 3.765 V falling; 220 kΩ yields 3.989 V rising, 3.839 V falling. Nominal bus hysteresis is respectively 0.330 and 0.150 V, not a fixed 0.200 V. Tolerances, output saturation and pull-up loading change these values. 4.7 kΩ is a reasonable starting pull-up, but validate propagation and pulse-width distortion (especially at 4x).

## RP2350 bench implementation

The owner has an RP2350 and LM317s. See [the bench adapter design plan](rp2350_adapter.md) for a USB-powered MCU, LM317 or Zener shunt initial supply, USB-only charge-pump alternative, proposed TX/RX component values, PIO/software references and validation steps. None of these adaptations has been bench-qualified. The GT60 remains the in-vehicle scan tool.

## Preferred starting point

Use the OBD Solutions STN21xx reference circuit (figure 20) as an electrical starting point; it uses an adjustable rail, MOSFET level-shifted high-side output, blocking diode and comparator receiver. Adapt only after verifying the exact components, loads and requirements. The Macchina M2 and community J1850VPW circuits are useful cross-checks, not mandatory standard circuits or evidence of compliance. The NXP MC33390 is a discontinued dedicated alternative, and the legacy AU5780A datasheet describes 4x receive capability; do not assume every old transceiver supports 4x transmission.

Test sequence: current-limited bench rail; scope passive and transmitted levels into known loads; confirm short-fault protection without PCM attached; attach isolated bench PCM and compare read-only query timing; verify frame CRC and arbitration; test long non-destructive transfers before any write and use 1x until stable. If the GT60 VCM is usable, retain its automotive front end and reverse-engineer only its tablet-to-VCM transport.

## References

- [SAE J1850 MAY2001, archived copy in USPTO record](https://ptacts.uspto.gov/ptacts/public-informations/petitions/1550976/download-documents?artifactId=QGQwZoktVLveEWpRa99iGOGx70-jm6KK_y9Ab1KTWpRpdVadxs8mUsI), tables 5–6 and network loading.
- [NXP MC33390 product page](https://www.nxp.com/products/MC33390), protected output and 4x wave-shaping control; consult linked data sheet for loading arrangements.
- [OBD Solutions STN21xx data sheet](https://www.scantool.net/scantool/downloads/206/stn21xx_ds_c.pdf#page=27), figure 20.
- [Macchina M2 automotive interfaces](https://docs.macchina.cc/product-documentation/m2-docs/detailed-reference/interfaces/).
- [Community J1850VPW reference project](https://www.untilbroken.com/index.php/articles/getting-started-with-j1850vpw).
- [TI comparator input common-mode note](https://www.ti.com/document-viewer/lit/html/SSZT114), and the exact comparator data sheet.
