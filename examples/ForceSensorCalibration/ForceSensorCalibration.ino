/*

    ForceSensorCalibration.ino

    Interactive zero and span calibration example for the Alps Alpine Force
    Sensor Board (Qwiic).

    Created 19 August 2026
    By Stone Maguire

*/

#include <AlpsAlpineSenseKit.h>
#include <math.h>

SenseKitForceSensor sensor;

static constexpr float GramsToNewtons = 0.00980665f;

void waitForBoardReady() {
  uint8_t dataReady = 0;
  while (!sensor.getDataReady(&dataReady) || dataReady == 0) {
    delay(100);
  }
}

void waitForEnter(const char* prompt) {
  Serial.println(prompt);
  Serial.println("Press Enter in the Serial Monitor to continue.");

  while (Serial.available() > 0) {
    Serial.read();
  }

  while (true) {
    if (Serial.available() > 0) {
      char character = (char)Serial.read();
      if ((character == '\n') || (character == '\r')) {
        while (Serial.available() > 0) {
          Serial.read();
        }
        return;
      }
    }
    delay(10);
  }
}

float readMassGrams() {
  while (true) {
    Serial.println("Enter the applied calibration mass in grams, then press Enter.");
    Serial.println("The application note recommends a 7 N to 10 N load (about 714 g to 1020 g).");

    while (Serial.available() == 0) {
      delay(10);
    }

    String line = Serial.readStringUntil('\n');
    line.trim();
    float massGrams = line.toFloat();

    if (massGrams > 0.0f) {
      return massGrams;
    }

    Serial.println("Enter a positive numeric mass in grams.");
  }
}

float convertRawVoltageToForceN(float rawVoltageV,
                                const SenseKitForceSensor::CalibrationValues& calibration) {
  float forceN;

  if (calibration.isSpanCalibrationValid) {
    // rawVoltageV is already (Vout - REF), so do not subtract zeroReferenceV again.
    forceN = calibration.slopeNPerV * rawVoltageV + calibration.offsetN;
  } else {
    // Nominal hardware conversion from the application note.
    static constexpr float AmplifierGain = 1.0f + 100000.0f / 4020.0f;
    static constexpr float BridgeSensitivityVPerN = 2.3e-3f * 3.3f;
    static constexpr float AmplifierSensitivityVPerN = BridgeSensitivityVPerN * AmplifierGain;
    forceN = rawVoltageV / AmplifierSensitivityVPerN;
  }

  // Suppress small negative readings caused by normal electrical noise.
  if ((forceN < 0.0f) && (fabs(forceN) < 0.2f)) {
    forceN = 0.0f;
  }

  return forceN;
}

void printRawAndConvertedForce(const char* label,
                               const SenseKitForceSensor::CalibrationValues& calibration) {
  float rawVoltageV;
  if (!sensor.getRawValues(&rawVoltageV)) {
    Serial.println("Could not read raw force voltage.");
    return;
  }

  Serial.print(label);
  Serial.print(" raw voltage (V): ");
  Serial.println(rawVoltageV, 6);
  Serial.print(label);
  Serial.print(" calculated force (N): ");
  Serial.println(convertRawVoltageToForceN(rawVoltageV, calibration), 3);
}

void setup() {
  Serial.begin(9600);
  delay(1000);
  sensor.begin();

  if (!sensor.isConnected()) {
    Serial.println("Force Sensor not found.");
    while (true) {}
  }

  Serial.println("Force Sensor calibration example");
  Serial.println("Configure the Serial Monitor to send a newline when pressing Enter.");
  waitForBoardReady();

  // 1-2. Read raw values and convert with the nominal/default conversion.
  SenseKitForceSensor::CalibrationValues defaultCalibration;
  printRawAndConvertedForce("Before calibration", defaultCalibration);

  // 3. Establish an unloaded zero reference.
  waitForEnter("Remove every load from the sensor and keep it still.");
  if (!sensor.performZeroCalibration()) {
    Serial.println("Could not request zero calibration.");
    while (true) {}
  }
  Serial.println("Zero calibration requested. Waiting for the board...");
  waitForBoardReady();
  Serial.println("Zero calibration complete.");

  // 4. Apply a known mass, convert it to newtons, and request span calibration.
  waitForEnter("Place a steady known mass on the sensor before continuing.");
  float massGrams = readMassGrams();
  float knownForceN = massGrams * GramsToNewtons;
  Serial.print("Using ");
  Serial.print(massGrams, 3);
  Serial.print(" g = ");
  Serial.print(knownForceN, 3);
  Serial.println(" N for span calibration.");

  if (!sensor.performSpanCalibration(knownForceN)) {
    Serial.println("Could not request span calibration.");
    while (true) {}
  }
  Serial.println("Span calibration requested. Keep the load steady while waiting...");
  waitForBoardReady();
  Serial.println("Span calibration complete.");

  // 5. Read the calibration values calculated by the board.
  SenseKitForceSensor::CalibrationValues calibration;
  if (!sensor.getCalibrationValues(&calibration)) {
    Serial.println("Could not read calibration values.");
    while (true) {}
  }

  Serial.print("Span calibration valid: ");
  Serial.println(calibration.isSpanCalibrationValid ? "yes" : "no");
  Serial.print("Slope (N/V): ");
  Serial.println(calibration.slopeNPerV, 6);
  Serial.print("Offset (N): ");
  Serial.println(calibration.offsetN, 6);
  Serial.print("Zero reference (V): ");
  Serial.println(calibration.zeroReferenceV, 6);

  // 6-7. Read raw values again and convert with the retrieved calibration.
  printRawAndConvertedForce("After calibration", calibration);
}

void loop() {
  float forceN;
  if (sensor.getFormattedValues(&forceN)) {
    Serial.print("Calibrated formatted force (N): ");
    Serial.println(forceN, 3);
  }

  delay(500);
}
