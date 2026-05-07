# Portable Multi-Rail Bench Power Supply
**Builder:** Shishir Pandey  
**GitHub:** github.com/Pandey-Shishir  
**Stage 1 complete. Stage 2 (ESP32 + INA219 + OLED) pending.**

---

## What was built
A portable bench power supply in a plastic enclosure with:
- Dual power input: 15V DC adapter + 3S1P 18650 battery pack
- Automatic OR-diode switchover between adapter and battery (no relay needed)
- CC/CV battery charging via XL4016 module (12.60V, 1A)
- BMS cell protection: JZK HX-3S-01 (overcharge, overdischarge, balancing)
- Three USB-A 5V outputs (one buck converter per port for fault isolation)
- Main power switch SW1 (adapter to bus)
- Battery isolation switch SW2 (prevents idle battery drain)

## Key components
- XL4016 CC/CV DC-DC charger (9A 250W, 7-32V in, 0.8-28V out)
- JZK HX-3S-01 BMS (10A, common-port: P- is both charge and discharge negative, NO separate C-)
- Sinowatt 30SP 18650 cells x3 (3000mAh, 15A, flat top) in 3-slot holder
- 1N5822 Schottky diodes (3A 40V) for D1, D2 (OR diodes) and blocking diode on XL4016 OUT+
- Yizhet adjustable buck converters x3 (set to 5V each)
- Hailege XL6009 boost converters x2 (12V and adjustable, pending)
- CJMCU INA219 x3 (I2C current sensors, pending)
- Diymore ESP32 Type-C dev board (pending)
- SSD1306 0.96in OLED (pending)
- Hanibos SPST rocker switches (SW1, SW2, spares for per-rail switching)
- RUNCCI-YUN USB-A panel mount sockets x3
- RUNCCI-YUN 4mm banana binding posts x10 (pending)
- WMYCONGCONG B10K potentiometers (for adjustable rail panel control, pending)

## Power architecture
```
15V adapter → fuse → SW1 → D1(1N5822) → common + bus
Battery → BMS P+ → SW2 → D2(1N5822) → common + bus
                    ↑ both cathodes join here

15V adapter → XL4016 IN+
XL4016 IN- → common GND bus
XL4016 OUT+ → 1N5822(blocking) → B+ node (battery+ and BMS B+)
XL4016 OUT- → BMS P- (charge return, common-port BMS)

common + bus → all converter Vin+
common GND bus → all converter Vin-
```

## BMS pin assignments (HX-3S-01)
- B+ pad (large, bottom): battery positive
- B- hole (bottom of left edge): battery negative
- B1 hole (MIDDLE of left edge): cell 1/2 junction (~3.7V from B-)
- B2 hole (TOP of left edge): cell 2/3 junction (~7.4V from B-)
- P+ pad (top right): load positive output
- P- pad (top left): load negative AND charge negative (common port, no separate C-)

**CRITICAL: B1 is MIDDLE hole, B2 is TOP hole. Do not swap.**

## XL4016 settings
- CV trimmer: clockwise = increase, counter-clockwise = decrease. Set to 12.60V.
- CC trimmer: clockwise = increase, counter-clockwise = decrease. Set to 1A.
- Both are 15-25 turn pots. Need 10-15 full turns to traverse full range.
- Red LED = CC mode (normal during charging). Green LED = CV mode (end of charge).

## Operating modes
| SW1 | SW2 | Adapter | Result |
|-----|-----|---------|--------|
| Closed | Any | Plugged in | Adapter powers bus via D1, battery charges via XL4016 |
| Open | Closed | Unplugged | Battery powers bus via D2, USB live |
| Any | Open | Unplugged | Everything off, zero battery drain |
| Open | Any | Plugged in | Battery charges only, bus dead |

## INA219 addresses (Stage 2)
- #1 (5V rail): A0=GND, A1=GND → 0x40
- #2 (3.3V rail): A0=3.3V, A1=GND → 0x41
- #3 (12V rail): A0=GND, A1=3.3V → 0x44
- OLED SSD1306: 0x3C

## ESP32 connections (Stage 2)
- VIN ← 5V rail
- GND ← common GND bus
- 3.3V out → INA219 VCC x3, OLED VCC
- GPIO21 = SDA (4.7k pullup to 3.3V)
- GPIO22 = SCL (4.7k pullup to 3.3V)

## Troubleshooting history
1. **BMS trip from swapped B1/B2**: B1 and B2 wires in wrong holes. Fixed by swapping. Reset by applying charge voltage via adapter.
2. **Battery back-feeding XL4016**: Added 1N5822 blocking diode on XL4016 OUT+ (anode toward XL4016, cathode toward battery).
3. **SW1 killing battery power**: OR diodes D1 and D2 were not yet in place. Fixed by adding both diodes.
4. **Multimeter spark**: Probes touched across output in current mode (near short circuit). Always use voltage mode (DC 20V) for routine checks. Current mode requires series connection.
5. **XL4016 trimmer confusion**: Clockwise = increase for BOTH trimmers. 15-25 turn pots need many full rotations to move meaningfully.

## What is confirmed working
- Automatic adapter-to-battery switchover (under 1ms, zero interruption)
- Battery charging confirmed (XL4016 red LED, voltage rising)
- BMS protection and cell balancing active
- Three USB ports all outputting 5V
- 7-port USB hub running from all three 5V outputs simultaneously
- SW1 and SW2 switching confirmed

## Next steps for Stage 2
1. Wire INA219 x3 in series on 5V, 3.3V, 12V rails
2. Connect ESP32 on I2C (GPIO21 SDA, GPIO22 SCL) with 4.7k pullups
3. Connect OLED to I2C bus
4. Write ESP32 firmware (Arduino, Adafruit INA219 and SSD1306 libraries)
5. Wire banana posts for 12V, 3.3V, adjustable outputs
6. Wire B10K pots for panel voltage control on adjustable rails
7. Replace fast-blow fuse with T3A 250V 5x20mm slow-blow
8. Tidy perfboard wiring

## Safety notes
- Fuse: currently fast-blow, replace with T3A slow-blow before regular use
- D1 and D2 must be 1N5822 (3A Schottky). Do NOT use 1N5819 (1A) or 1N5408 (not Schottky)
- XL4016 blocking diode on OUT+ is essential to prevent battery drain when adapter absent
- Set XL4016 CV to exactly 12.60V with multimeter BEFORE connecting battery
- Never put multimeter in current mode across output terminals (will spark/blow meter fuse)
