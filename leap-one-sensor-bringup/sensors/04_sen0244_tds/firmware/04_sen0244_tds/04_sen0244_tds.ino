/*
 * 04_sen0244_tds — DFRobot SEN0244 TDS / EC (Gravity Analog)
 * Board: Teensy 4.1 | STATUS: PARTIAL — zero + wet/dry confirmed,
 *                                       salt/conductivity test pending
 *
 * LIBRARY: none. Analog only. DFRobot's example is analogRead() plus
 * the polynomial below.
 *
 * WIRING:
 *   Probe (2-pin white XH) -> 2-pin socket on the signal board
 *   Board 3-pin PH2.0:
 *     BLACK -> GND
 *     RED   -> 3.3V
 *     BLUE  -> A1 (pin 15)
 *
 * !! VREF MUST MATCH THE ACTUAL SUPPLY. The board's excitation
 *    amplitude scales with VCC, so volts-per-ppm scales with it too.
 *    DFRobot's example uses 5.0 because they power it from an Uno.
 *    At 3.3 V supply, VREF must be 3.3 or every ppm value is ~1.5x off.
 *
 * Output saturates at 2.3 V ~ 1000 ppm. That is an op-amp ceiling,
 * not a fault — heavily salted water will simply flatline.
 *
 * Probe is waterproof for long-term immersion but NOT above 55 C.
 * Excitation is AC (anti-polarisation), so a multimeter across the
 * pins tells you nothing.
 */

#define TDS_PIN A1
#define VREF    3.3      // MUST equal the actual supply voltage

// Temperature for compensation. Conductivity changes ~2 %/degC.
// The probe has NO temperature sensor — DFRobot's code hardcodes 25.
// TODO: replace with a live reading from the DS18B20 (blocked on 4.7k resistor).
#define WATER_TEMP_C 25.0

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000);

  analogReadResolution(12);
  analogReadAveraging(16);

  analogRead(TDS_PIN);     // discard first conversion

  Serial.println("raw,volts,tds_ppm");
}

void loop() {
  int   raw = analogRead(TDS_PIN);
  float v   = raw * VREF / 4095.0;

  // DFRobot's transfer function
  float comp = v / (1.0 + 0.02 * (WATER_TEMP_C - 25.0));
  float tds  = (133.42 * comp * comp * comp
              - 255.86 * comp * comp
              + 857.39 * comp) * 0.5;

  Serial.printf("%d,%.3f,%.1f\n", raw, v, tds);
  delay(500);
}

/*
 * MEASURED PERFORMANCE
 *   Zero (dry, in air):  4-5 counts / 0.003 V / ~1.4 ppm  — excellent
 *   Noise (air):         2-7 counts
 *   Tap water:           ~370 counts / 0.298 V / ~118 ppm  (~236 uS/cm)
 *   Response:            effectively instant (one sample)
 *
 * NOTE ON THE TAP WATER FIGURE: assumes 25 C. Real tap water is
 * ~18-20 C here, so at 2 %/degC the true value is roughly 10 % higher,
 * ~130 ppm. This is the DS18B20 dependency in practice.
 *
 * STILL TO TEST
 *   [ ] Salt test — dissolve salt, confirm ppm climbs. THIS IS THE REAL
 *       TEST. Wet/dry response alone does not prove it measures
 *       conductivity rather than presence of water.
 *   [ ] Saturation — keep adding salt, confirm flatline near 1000 ppm
 *   [ ] Recovery — rinse, return to plain water, confirm return to ~118
 *
 * SOIL USE — READ THIS
 *   Do NOT push this probe into soil. It is a TWO-ELECTRODE probe;
 *   in soil the reading is dominated by contact resistance (how firmly
 *   soil packs against the metal), not by salinity. The polynomial also
 *   maps voltage to dissolved solids IN WATER, which soil is not.
 *
 *   For soil salinity use a 1:5 EXTRACT:
 *     1. Air-dry the soil, break up clumps
 *     2. 20 g soil + 100 mL DISTILLED water (1:5 by weight)
 *     3. Shake/stir ~30 min
 *     4. Settle or filter
 *     5. Measure the clear supernatant
 *   EC (uS/cm) ~ ppm x 2. Typical potting mix: 200-800 uS/cm.
 *   Distilled water matters — tap water is already ~120 ppm here.
 *
 *   For unattended IN-SITU soil EC this is the wrong sensor entirely;
 *   that needs an RS485 4-electrode probe (e.g. DFRobot SEN0601/SEN0604).
 *
 * OPEN: absolute ppm accuracy needs a conductivity standard
 *       (e.g. 1413 uS/cm) — not in the BOM.
 */
