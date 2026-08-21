/*
 * 00_i2c_scan — I2C bus scanner
 * Board: Teensy 4.1 | Arduino IDE 2.x
 *
 * Run this FIRST whenever adding an I2C device.
 * Do not assume an address from a datasheet — several parts in this
 * project ship with addresses that differ from their documentation.
 *
 * Known addresses in this project:
 *   0x62  SCD41   (CO2 / T / RH)
 *   0x76  BME688  (T / P / RH / gas)   <- 0x77 if ADR jumper cut
 *
 * Pull-ups: verified working with Teensy 4.1 INTERNAL pull-ups only,
 * at 100 kHz on short breadboard wiring. No external resistors fitted.
 * If a device intermittently disappears, drop to 50 kHz before
 * suspecting hardware.
 */

#include <Wire.h>

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000);

  Wire.begin();
  Wire.setClock(100000);
  delay(1000);              // SCD4x needs ~1 s after power-up before it responds

  Serial.println("Scanning I2C bus...");

  int found = 0;
  for (byte addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.printf("  Found 0x%02X", addr);
      if (addr == 0x62) Serial.print("  (SCD41)");
      if (addr == 0x76) Serial.print("  (BME688)");
      if (addr == 0x77) Serial.print("  (BME688 alt / BME680)");
      Serial.println();
      found++;
    }
  }

  Serial.printf("%d device(s) found\n", found);
  if (found == 0) {
    Serial.println("Nothing found. Check in this order:");
    Serial.println("  1. SDA/SCL swapped (SDA=18, SCL=19)");
    Serial.println("  2. Power present at the sensor end (measure it)");
    Serial.println("  3. Try Wire.setClock(50000)");
  }
}

void loop() {}
