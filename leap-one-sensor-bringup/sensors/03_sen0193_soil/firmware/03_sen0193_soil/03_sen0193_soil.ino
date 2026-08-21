/*
 * 03_sen0193_soil — DFRobot SEN0193 capacitive soil moisture
 * Board: Teensy 4.1 | STATUS: PASS (calibrated 2026-08-10)
 *
 * LIBRARY: none. DFRobot ships no library for this part — their
 * wiki example is a bare analogRead() print. Nothing to install.
 *
 * WIRING:
 *   BLACK -> GND
 *   RED   -> 3.3V     <- NOT 5V, see below
 *   BLUE  -> A0 (pin 14)
 *
 * WHY 3.3 V: DFRobot specs 0-3.0 V output at 5 V supply. That is a
 * TYPICAL figure, not a guaranteed max, and Teensy analog pins are
 * not 5 V tolerant. At 3.3 V the output physically cannot exceed the
 * rail. No divider needed. Span is not meaningfully lost — 1300 counts
 * at 12-bit vs ~260 in DFRobot's 10-bit/5 V example.
 *
 * !! THE RELATIONSHIP IS INVERSE — the value goes DOWN as moisture
 *    goes UP. Air gives the HIGHER number.
 *
 * !! RECALIBRATE PER UNIT. Do not use DFRobot's 520/260 example values
 *    — those are 10-bit at 5 V.
 */

#define SOIL_PIN A0

// ---- CALIBRATION — measured on THIS unit, 3.3 V, 12-bit ----
#define AIR_VALUE   3090    // probe dry in open air        = 0 %
#define WATER_VALUE 1790    // probe in water, to the line  = 100 %
// Span 1300 counts / 1.05 V
// To recalibrate: print raw, hold in dry air, record; then in water, record.

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000);

  analogReadResolution(12);
  analogReadAveraging(16);

  analogRead(SOIL_PIN);    // discard first conversion — first sample after
                           // reset reads high (measured 3568, impossible)

  Serial.println("raw,volts,moisture_pct");
}

void loop() {
  int   raw = analogRead(SOIL_PIN);
  float v   = raw * 3.3 / 4095.0;
  float pct = (AIR_VALUE - raw) * 100.0 / (AIR_VALUE - WATER_VALUE);

  Serial.printf("%d,%.3f,%.1f\n", raw, v, pct);
  delay(500);
}

/*
 * MEASURED PERFORMANCE
 *   Noise (stable air):    +/-10 counts   (<1 % of span)
 *   Noise (in water):      +/-2 counts    (0.15 %)
 *   Repeatability:         21 counts between immersions (1.6 % FS)
 *   Potted plant, full:    ~2074 raw = 78 %
 *
 * GOTCHAS FOUND DURING TESTING
 *   1. INSERTION DEPTH DOMINATES. The probe senses along the whole
 *      exposed fork. Half-inserted reads ~the midpoint of air and soil
 *      regardless of moisture. Depth must be identical every time —
 *      mark the shaft or build a fixed-depth mount.
 *   2. SETTLING TAKES 1-2 MINUTES in soil, not 30 s. Wait until
 *      consecutive samples stop trending.
 *   3. A DAMP PROBE READS AS MOISTURE. After water, air settled at
 *      3077 instead of 3090. Dry thoroughly before any air reading.
 *   4. YOUR HAND IS A DIELECTRIC. Approaching the probe drags the
 *      reading down by several hundred counts. Let go and step back.
 *
 * HANDLING
 *   - Never submerge past the marked line. Water wicking up the
 *     exposed traces is the most-reported failure for this board.
 *   - Insert into loose soil; bending cracks the coating.
 *   - Firm soil against both faces — air gaps read falsely dry.
 *   - Rinse and dry after fertilised soil; salt residue causes drift.
 */
