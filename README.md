# Portable Multi-Rail Bench Power Supply

**Builder:** Shishir Pandey
**GitHub:** [github.com/Pandey-Shishir](https://github.com/Pandey-Shishir)
**LinkedIn:** [linkedin.com/in/shishir-pandey-15a0461a4](https://linkedin.com/in/shishir-pandey-15a0461a4)

A portable, battery-backed, multi-rail DC bench power supply built from discrete modules on perfboard, housed in a plastic enclosure. Provides regulated 5V USB output, automatic mains-to-battery switchover via OR diodes, CC/CV battery charging, and BMS cell protection. Stage 2 will add real-time monitoring via ESP32, INA219 current sensors, and an SSD1306 OLED display.

---

## Build Status

| Stage | Description | Status |
|-------|-------------|--------|
| Stage 1 | Power management, OR diode switchover, USB 5V output | **Complete** |
| Stage 2 | ESP32 monitoring, INA219 sensors, OLED display, banana posts | Pending |

---

## Build Photos

**Stage 1 complete: all three USB ports live, 7-port hub running from battery**

![USB hub fully powered from PSU](docs/images/05_usb_hub_running.jpg)

**Internals: full assembly with buck converters, BMS, XL4016, battery pack, and perfboard wiring hub**

![Full internals view](docs/images/04_internals_full.jpg)

**BMS (HX-3S-01) with Sinowatt 30SP cells, balance wires, and XL4016 red LED indicating CC charging mode**

![BMS and battery close-up](docs/images/03_bms_closeup.jpg)

**Early build: XL4016 CC/CV charger with heatsink, battery holder, and perfboard layout**

![Early build stage](docs/images/02_early_build_xl4016.jpg)

**Enclosure with switches drilled and mounted before wiring**

![Enclosure early stage](docs/images/01_enclosure_empty.jpg)

---

## Features

- Dual power input: 15V DC adapter and 3S1P 18650 battery pack
- Automatic OR-diode switchover between adapter and battery (no relay, no microcontroller)
- CC/CV battery charging via XL4016 module (12.60V, 1A)
- JZK HX-3S-01 BMS: overcharge, overdischarge, overcurrent, short circuit protection, and cell balancing
- Three independent USB-A 5V outputs (one buck converter per port for per-port fault isolation)
- Main power switch SW1 (adapter to bus) and battery isolation switch SW2 (prevents idle battery drain)
- Stage 2 (pending): live voltage and current monitoring on OLED, optional WiFi dashboard via ESP32 web server

---

## Component List

### Power Input and Switching

| Component | Part / SKU | Qty | Role |
|-----------|-----------|-----|------|
| DC barrel jack | RUNCCI-YUN 5.5x2.1mm panel mount | 1 | 15V adapter input |
| Main power switch | Hanibos SPST round rocker, 6A/250V | 1 | SW1: adapter to bus |
| Battery discharge switch | Hanibos SPST round rocker | 1 | SW2: battery isolation |
| Fuse holder | WANGCL 5x20mm panel mount, 10A rated | 1 | Input fuse |
| Fuse | T3A 250V 5x20mm slow-blow | 1 | (Replace fast-blow before regular use) |
| 15V adapter | 15V 3A DC, AC230V input | 1 | Primary power source |

### Battery and Protection

| Component | Part / SKU | Qty | Role |
|-----------|-----------|-----|------|
| 18650 cells | Sinowatt 30SP, 3000mAh, 15A, flat top | 3 | 3S1P pack, 9V to 12.6V |
| Battery holder | 7PCS 18650 holder bundle, 3-slot | 1 | Series configuration |
| BMS | JZK HX-3S-01, 3S, 10A | 1 | Cell protection and balancing |
| Charger module | XL4016 CC/CV, 9A 250W, 7-32V in | 1 | Charges at 12.60V / 1A |
| Blocking diode | 1N5822 Schottky, 3A 40V | 1 | Prevents battery back-feed into XL4016 OUT+ |
| OR diode D1 | 1N5822 Schottky, 3A 40V | 1 | AC adapter path to common + bus |
| OR diode D2 | 1N5822 Schottky, 3A 40V | 1 | Battery discharge path to common + bus |

> **Note:** D1 and D2 must be 1N5822 (3A Schottky). Do not substitute 1N5819 (1A only) or 1N5408 (not Schottky, too slow).

### DC-DC Converters

| Converter | Module | Set Voltage | Role |
|-----------|--------|-------------|------|
| Buck 1 | Yizhet adjustable buck, 3-40V in | 5.0V | 5V USB output port 1 |
| Buck 2 | Yizhet adjustable buck | 5.0V | 5V USB output port 2 |
| Buck 3 | Yizhet adjustable buck | 5.0V | 5V USB output port 3 |
| Boost 1 | Hailege XL6009, 3-30V in | 12.0V | 12V banana post output (Stage 2) |
| Boost 2 | Hailege XL6009 | Adjustable | Variable output (Stage 2) |

### Monitoring (Stage 2)

| Component | Part | Qty | Role |
|-----------|------|-----|------|
| Current sensor | CJMCU INA219, I2C, bidirectional | 3 | Monitors 5V, 3.3V, 12V rails |
| Microcontroller | Diymore ESP32, Type-C, CH340C | 1 | I2C master, OLED driver, WiFi dashboard |
| Display | SSD1306 OLED, 0.96in, 128x64, I2C | 1 | Live voltage and current readout |

### Panel and Wiring

| Component | Part | Qty | Role |
|-----------|------|-----|------|
| USB sockets | RUNCCI-YUN USB-A panel mount, 4-pin | 3 | USB output ports |
| Binding posts | RUNCCI-YUN 4mm banana socket, 10pcs | 6 | Voltage output terminals (Stage 2) |
| Power wire | Gruiqrd 18AWG silicone, 2.5m red + 2.5m black | 1 kit | Main power paths |
| Signal wire | TA-VIGOR 22AWG 7-colour silicone | 1 kit | Balance wires and I2C bus |
| Perfboard | 78pcs PCB kit, double-sided | 1 kit | Main wiring hub |
| Potentiometers | WMYCONGCONG B10K WH148, 20pcs | 2 | Panel voltage control on adjustable rails (Stage 2) |
| Enclosure | Plastic food container (repurposed) | 1 | Housing |

---

## System Architecture

### Power Path

```
15V adapter --> fuse --> SW1 --> D1(1N5822) --> common + bus
Battery --> BMS P+ --> SW2 --> D2(1N5822) --> common + bus
                                               (D1 and D2 cathodes join here)

15V adapter --> fuse --> XL4016 IN+
XL4016 IN- --> common GND bus
XL4016 OUT+ --> 1N5822(blocking) --> B+ node (battery+ / BMS B+)
XL4016 OUT- --> BMS P- (charge return, common-port BMS)

common + bus --> all converter Vin+
common GND bus --> all converter Vin-
```

The OR diodes mean whichever source presents a higher voltage automatically supplies the bus. Switchover from adapter to battery is under 1ms with no interruption to output. The charging path is fully independent of SW1: the battery charges whenever the adapter is present, regardless of SW1 position.

### Operating Modes

| SW1 | SW2 | Adapter | Result |
|-----|-----|---------|--------|
| Closed | Any | Plugged in | Adapter powers bus via D1, battery charges via XL4016 |
| Open | Closed | Unplugged | Battery powers bus via D2, USB live |
| Any | Open | Unplugged | Everything off, zero battery drain |
| Open | Any | Plugged in | Battery charges only, bus dead |

### BMS Pin Assignments (HX-3S-01)

| Pin | Location on board | Connects to |
|-----|------------------|-------------|
| B+ | Large pad, bottom | Battery pack positive terminal |
| B- | Small hole, bottom of left edge | Battery pack negative terminal |
| B1 | Small hole, **middle** of left edge | Cell 1/2 junction (~3.7V from B-) |
| B2 | Small hole, **top** of left edge | Cell 2/3 junction (~7.4V from B-) |
| P+ | Large pad, top right | D2 anode and XL4016 blocking diode junction |
| P- | Large pad, top left | XL4016 OUT- and common GND bus |

> **Critical:** B1 is the **middle** hole, B2 is the **top** hole. Swapping these causes the BMS to trip immediately into protection.

This is a common-port BMS: P- serves as both discharge negative and charge negative. There is no separate C- pin.

### INA219 I2C Addresses (Stage 2)

| Sensor | Rail | A0 | A1 | Address |
|--------|------|----|----|---------|
| INA219 #1 | 5V | GND | GND | 0x40 |
| INA219 #2 | 3.3V | 3.3V | GND | 0x41 |
| INA219 #3 | 12V | GND | 3.3V | 0x44 |
| SSD1306 OLED | n/a | n/a | n/a | 0x3C |

### ESP32 Pin Assignments (Stage 2)

| ESP32 Pin | Connects to |
|-----------|------------|
| VIN | 5V rail (buck output) |
| GND | Common GND bus |
| 3.3V out | INA219 VCC x3, OLED VCC |
| GPIO21 (SDA) | INA219 x3 SDA, OLED SDA (4.7k pullup to 3.3V) |
| GPIO22 (SCL) | INA219 x3 SCL, OLED SCL (4.7k pullup to 3.3V) |

---

## XL4016 Charger Setup

| Trimmer | Direction | Set to |
|---------|-----------|--------|
| CV (voltage) | Clockwise increases, counter-clockwise decreases | 12.60V |
| CC (current) | Clockwise increases, counter-clockwise decreases | 1.0A |

Both trimmers are 15 to 25 turn pots. Several turns changes almost nothing; you need 10 to 15 full rotations to traverse the full range.

Red LED = CC mode (current limiting, normal during charging). Green LED = CV mode (voltage holding, end of charge).

---

## Troubleshooting Log

### 1. BMS protection trip from swapped balance wires
**Symptom:** Battery measured 11.11V but BMS P+ to P- read only 0.3 to 1V. No output from battery.
**Cause:** B1 and B2 wires were in each other's holes. BMS detected impossible cell voltages and locked all FETs.
**Fix:** Swapped the wires. Connected adapter to send charge voltage to BMS. BMS detected valid voltages and released protection latch. P+ to P- immediately read 11.30V.

### 2. Battery back-feeding XL4016
**Symptom:** XL4016 red LED lit with adapter unplugged. Battery draining slowly with no load.
**Cause:** XL4016 internal circuitry powered itself from battery voltage appearing on OUT+.
**Fix:** Added 1N5822 blocking diode in series on XL4016 OUT+ (anode toward XL4016, cathode toward battery).

### 3. SW1 killing battery power
**Symptom:** Closing SW1 (adapter connected) caused everything to turn off.
**Cause:** OR diodes D1 and D2 not yet in place. 15V adapter and 10.6V battery directly on same bus wire, causing voltage conflict and BMS trip.
**Fix:** Added D1 in adapter path and D2 in battery path, both cathodes meeting at common + bus.

### 4. Multimeter spark (current mode across output terminals)
**Symptom:** Spark at XL4016 output, meter overload indicator.
**Cause:** Meter in current (A) mode and probes touched across OUT+ and OUT-. Current mode is internally near short circuit.
**Lesson:** Current measurement requires breaking the circuit and putting meter in series. Always use DC voltage mode (20V range) for routine checks.

### 5. XL4016 trimmer direction confusion
Clockwise increases for both CV and CC trimmers. 15 to 25 turn pots need many full rotations to move meaningfully.

---

## Safety Notes

- Replace the fast-blow fuse with T3A 250V 5x20mm slow-blow before regular use. Fast-blow may nuisance-trip on converter inrush current at power-on.
- D1 and D2 must be 1N5822 (3A Schottky). Do not use 1N5819 (1A) or 1N5408 (not Schottky).
- The 1N5822 blocking diode on XL4016 OUT+ is essential. Without it, the battery back-feeds the XL4016 when the adapter is absent.
- Set XL4016 CV to exactly 12.60V with multimeter (DC 20V range) before connecting battery or BMS.
- Never connect multimeter in current (A) mode directly across a powered output. Always break the circuit and put meter in series.
- Do not leave battery charging completely unattended for the first two or three sessions.
- XL4016 heatsink will be warm during 1A charging. If too hot to hold for 3 seconds, reduce CC trimmer.

---

## Stage 2 Plan

1. Wire INA219 x3 in series on 5V, 3.3V, and 12V rails
2. Connect ESP32 on I2C (GPIO21 SDA, GPIO22 SCL) with 4.7k pullup resistors to 3.3V
3. Connect SSD1306 OLED to I2C bus
4. Write ESP32 firmware (see `firmware/` directory)
5. Wire banana binding posts for 12V, 3.3V, and adjustable outputs
6. Wire B10K potentiometers for panel voltage control on adjustable rails
7. Replace fast-blow fuse with T3A slow-blow
8. Tidy perfboard wiring

---

## Repository Structure

```
bench-psu/
├── README.md
├── docs/
│   ├── bench_psu_project_full.docx   Full project documentation
│   └── bench_psu_project_summary.md  Quick reference summary
└── firmware/
    └── bench_psu_monitor/
        └── bench_psu_monitor.ino     ESP32 firmware (Stage 2)
```

---

## Licence

MIT
