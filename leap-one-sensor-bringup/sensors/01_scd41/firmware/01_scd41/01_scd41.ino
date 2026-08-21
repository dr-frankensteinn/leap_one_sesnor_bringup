/*
 * 01_scd41 — Sensirion SEK-SCD41 (CO2 / Temperature / Humidity)
 * Board: Teensy 4.1 | STATUS: PASS (validated 2026-08-10)
 *
 * LIBRARY: "Sensirion I2C SCD4x" (Library Manager)
 *          + dependency "Sensirion Core" — install separately,
 *            it does not always auto-pull.
 *
 * !! v2.0 RENAMED THE CLASS. Pre-2025 tutorials will NOT compile:
 *      SensirionI2CScd4x  ->  SensirionI2cScd4x   (lowercase 'c')
 *      begin(Wire)        ->  begin(Wire, addr)
 *      getDataReadyFlag   ->  getDataReadyStatus
 *      xxxTicks           ->  xxxRaw
 *
 * WIRING — the cable colours do NOT match Sensirion's datasheet.
 * Their Jan-2021 technical description says yellow=SCL, green=SDA.
 * The unit tested is the OPPOSITE. Verified working:
 *      GREEN  -> SCL  -> pin 19
 *      YELLOW -> SDA  -> pin 18
 *      RED    -> VDD  -> 3.3V   (NOT VIN — 5V would damage the Teensy)
 *      BLACK  -> GND  -> GND
 * Label the physical cable. Do not re-derive from the PDF.
 *
 * MEASURED: baseline 408-426 ppm, 188 samples, 0 failures,
 *           cold boot verified. Response time tau63 = 60 s (datasheet).
 */

#include <Wire.h>
#include <SensirionI2cScd4x.h>

#ifdef NO_ERROR
#undef NO_ERROR
#endif
#define NO_ERROR 0

SensirionI2cScd4x sensor;
static char errMsg[64];
static int16_t err;

uint32_t nGood = 0, nFail = 0, nZero = 0;
uint32_t tStart = 0;
uint16_t co2Min = 65535, co2Max = 0;

void setup() {
  Serial.begin(115200);
  // NOTE: this line also provides the ~1 s power-up settling the SCD4x needs.
  // If removed for a headless build, replace with delay(1000).
  while (!Serial && millis() < 3000);

  Wire.begin();
  Wire.setClock(100000);
  sensor.begin(Wire, SCD41_I2C_ADDR_62);
  delay(30);

  // Must stop first — the sensor rejects config commands while
  // periodic measurement is running, and it may still be running
  // from a previous session.
  err = sensor.stopPeriodicMeasurement();
  Serial.printf("stop: %s\n", err == NO_ERROR ? "OK" : "FAILED");
  delay(500);

  uint64_t sn = 0;
  err = sensor.getSerialNumber(sn);
  if (err != NO_ERROR) {
    errorToString(err, errMsg, sizeof errMsg);
    Serial.printf("SERIAL READ FAILED: %s  <-- boot did NOT recover\n", errMsg);
    return;
  }
  Serial.print("Serial: 0x");
  Serial.print((uint32_t)(sn >> 32), HEX);
  Serial.println((uint32_t)(sn & 0xFFFFFFFF), HEX);

  err = sensor.startPeriodicMeasurement();
  Serial.printf("start: %s\n", err == NO_ERROR ? "OK" : "FAILED");

  tStart = millis();
  Serial.println("time_s,co2,temp,rh");
}

void loop() {
  bool ready = false;
  if (sensor.getDataReadyStatus(ready) != NO_ERROR) { nFail++; delay(200); return; }
  if (!ready) { delay(200); return; }

  uint16_t co2 = 0; float t = 0, rh = 0;
  err = sensor.readMeasurement(co2, t, rh);

  if (err != NO_ERROR) {
    nFail++;
    errorToString(err, errMsg, sizeof errMsg);
    Serial.printf("# read fail: %s\n", errMsg);
  } else if (co2 == 0) {
    nZero++;                       // sensor returns 0 for invalid samples
  } else {
    nGood++;
    if (co2 < co2Min) co2Min = co2;
    if (co2 > co2Max) co2Max = co2;
    Serial.printf("%lu,%u,%.2f,%.1f\n", (millis() - tStart) / 1000, co2, t, rh);
  }

  // health summary every 5 min — this is the stability result
  static uint32_t lastRep = 0;
  if (millis() - lastRep > 300000) {
    lastRep = millis();
    Serial.printf("# %lu min | good %lu  fail %lu  zero %lu | co2 %u-%u ppm\n",
                  (millis() - tStart) / 60000, nGood, nFail, nZero, co2Min, co2Max);
  }

  // Periodic mode updates every 5 s regardless of this delay.
  delay(1000);
}
