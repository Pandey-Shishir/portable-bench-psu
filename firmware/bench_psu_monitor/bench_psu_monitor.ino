/*
 * bench_psu_monitor.ino
 * Portable Multi-Rail Bench Power Supply - Stage 2 Monitoring Firmware
 * Builder: Shishir Pandey | github.com/Pandey-Shishir
 *
 * Hardware:
 *   Diymore ESP32 (Type-C, CH340C)
 *   CJMCU INA219 x3  (0x40 = 5V rail, 0x41 = 3.3V rail, 0x44 = 12V rail)
 *   SSD1306 0.96in OLED 128x64  (0x3C)
 *
 * Pin assignments:
 *   GPIO21 = SDA  (4.7k pullup to 3.3V)
 *   GPIO22 = SCL  (4.7k pullup to 3.3V)
 *   VIN    = 5V rail
 *   GND    = common GND bus
 *   3.3V   = INA219 VCC x3, OLED VCC
 *
 * Libraries required (install via Arduino Library Manager):
 *   Adafruit INA219
 *   Adafruit SSD1306
 *   Adafruit GFX Library
 *   Wire (built-in)
 *
 * Board: ESP32 Dev Module (ESP32 Arduino core)
 */

#include <Wire.h>
#include <Adafruit_INA219.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>

// -------------------------------------------------------------------------
// Hardware configuration
// -------------------------------------------------------------------------

#define OLED_WIDTH   128
#define OLED_HEIGHT   64
#define OLED_ADDR   0x3C
#define OLED_RESET    -1   // no reset pin

#define INA219_5V_ADDR   0x40
#define INA219_3V3_ADDR  0x41
#define INA219_12V_ADDR  0x44

#define SDA_PIN 21
#define SCL_PIN 22

#define POLL_INTERVAL_MS 500

// -------------------------------------------------------------------------
// Objects
// -------------------------------------------------------------------------

Adafruit_INA219 ina219_5v(INA219_5V_ADDR);
Adafruit_INA219 ina219_3v3(INA219_3V3_ADDR);
Adafruit_INA219 ina219_12v(INA219_12V_ADDR);
Adafruit_SSD1306 display(OLED_WIDTH, OLED_HEIGHT, &Wire, OLED_RESET);

// -------------------------------------------------------------------------
// Rail data structure
// -------------------------------------------------------------------------

struct Rail {
  const char* label;
  float busVoltage;   // V
  float current_mA;   // mA
  bool  ok;           // false if sensor failed to respond
};

Rail rails[3] = {
  { " 5V", 0.0f, 0.0f, false },
  { "3V3", 0.0f, 0.0f, false },
  { "12V", 0.0f, 0.0f, false }
};

// -------------------------------------------------------------------------
// Setup
// -------------------------------------------------------------------------

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);

  // INA219 initialisation
  rails[0].ok = ina219_5v.begin();
  rails[1].ok = ina219_3v3.begin();
  rails[2].ok = ina219_12v.begin();

  if (!rails[0].ok) Serial.println("INA219 0x40 (5V) not found");
  if (!rails[1].ok) Serial.println("INA219 0x41 (3V3) not found");
  if (!rails[2].ok) Serial.println("INA219 0x44 (12V) not found");

  // OLED initialisation
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("SSD1306 not found - check wiring and I2C address");
    // Continue without OLED so serial output still works
  } else {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("PSU Monitor");
    display.println("Initialising...");
    display.display();
    delay(1000);
  }
}

// -------------------------------------------------------------------------
// Reading helpers
// -------------------------------------------------------------------------

void readRails() {
  if (rails[0].ok) {
    rails[0].busVoltage = ina219_5v.getBusVoltage_V();
    rails[0].current_mA = ina219_5v.getCurrent_mA();
  }
  if (rails[1].ok) {
    rails[1].busVoltage = ina219_3v3.getBusVoltage_V();
    rails[1].current_mA = ina219_3v3.getCurrent_mA();
  }
  if (rails[2].ok) {
    rails[2].busVoltage = ina219_12v.getBusVoltage_V();
    rails[2].current_mA = ina219_12v.getCurrent_mA();
  }
}

// -------------------------------------------------------------------------
// Display update
// -------------------------------------------------------------------------

void updateOLED() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  // Header row
  display.setCursor(0, 0);
  display.print("Rail  Volt    Curr");
  display.drawLine(0, 9, OLED_WIDTH - 1, 9, SSD1306_WHITE);

  // One row per rail: label | voltage | current
  for (int i = 0; i < 3; i++) {
    int y = 13 + (i * 17);
    display.setCursor(0, y);
    display.print(rails[i].label);
    display.print(" ");

    if (!rails[i].ok) {
      display.print("  --    --");
    } else {
      // Voltage: 5 chars (e.g. "12.34")
      char vStr[8];
      dtostrf(rails[i].busVoltage, 5, 2, vStr);
      display.print(vStr);
      display.print("V ");

      // Current: show mA below 1000, A above
      if (rails[i].current_mA < 1000.0f) {
        char iStr[8];
        dtostrf(rails[i].current_mA, 5, 1, iStr);
        display.print(iStr);
        display.print("mA");
      } else {
        char iStr[8];
        dtostrf(rails[i].current_mA / 1000.0f, 4, 2, iStr);
        display.print(iStr);
        display.print(" A");
      }
    }
  }

  display.display();
}

// -------------------------------------------------------------------------
// Serial debug output
// -------------------------------------------------------------------------

void printSerial() {
  for (int i = 0; i < 3; i++) {
    Serial.print(rails[i].label);
    Serial.print(": ");
    if (!rails[i].ok) {
      Serial.println("SENSOR ERROR");
    } else {
      Serial.print(rails[i].busVoltage, 2);
      Serial.print(" V  ");
      Serial.print(rails[i].current_mA, 1);
      Serial.println(" mA");
    }
  }
  Serial.println("---");
}

// -------------------------------------------------------------------------
// Main loop
// -------------------------------------------------------------------------

void loop() {
  readRails();
  updateOLED();
  printSerial();
  delay(POLL_INTERVAL_MS);
}
