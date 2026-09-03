/*

    ForceSensorCalibration.ino

    Interactive zero and span calibration example for the Alps Alpine Force
    Sensor Board (Qwiic).

    Created 19 August 2026
    By Stone Maguire

*/

/*

Copyright (c) 2026 Alps Alpine North America, Inc.

This software is provided by Alps Alpine North America, Inc. ("Alps Alpine") and is being licensed, not sold. Licensee acknowledges that the Software contains copyrighted material.
Redistribution and use in source and binary forms, with or without modification, are permitted, provided that the following conditions are met:

1. Redistribution of source code must retain the above copyright notice, this list of conditions and the following disclaimer.
2. Redistributions in binary form must reproduce the above copyright notice, this list of conditions and the following disclaimer in the documentation and/or other materials provided with the distribution. These terms are subject to modification at any time and without notice. User is responsible to check this webpage to confirm the latest version.
3. Neither the name of Alps Alpine nor the names of other contributors to this software may be used to endorse or promote products derived from this software without specific written permission.
4. This software, including modifications and/or derivative works of this software must only be used in conjunction with devices by or for Alps Alpine.
5. This software, including modifications and/or derivative works of this software must be only used on hardware that contains at least one Alps Alpine component or device.
6. Redistribution and use of this software other than as permitted under this license is null and void and will automatically terminate your rights under this license.

Alps Alpine does not grant any express or implied right to Licensee under any patents, copyrights, trademarks, trade secret or any other intellectual property or proprietary right.

THIS SOFTWARE IS PROVIDED BY ALPS ALPINE AND CONTRIBUTORS "AS IS" AND ANY EXPRESS, IMPLIED OR STATUTORY WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT OF THIRD PARTY INTELLECTUAL PROPERTY RIGHTS ARE DISCLAIMED TO THE FULLEST EXTENT PERMITTED BY LAW. IN NO EVENT SHALL ALPS ALPINE OR CONTRIBUTORS
BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

*/

#include <AlpsAlpineSenseKit.h>
#include <math.h>

/**
 *
 * These boards use Wire1 for the on-board Qwiic connect port
 *
 *
 */
#if defined(ARDUINO_UNOR4_WIFI) || defined(ARDUINO_NANO_R4) || defined(ARDUINO_UNO_Q)
SenseKitForceSensor sensor(SenseKitForceSensor::DefaultI2CAddress, Wire1);
#else
SenseKitForceSensor sensor;
#endif

static constexpr float GramsToNewtons = 0.00980665f;

void waitForBoardReady() {
  uint8_t dataReady = 0;
  while (!sensor.getDataReady(&dataReady) || dataReady == 0) {
    delay(100);
  }
}

void waitForEnter(const char* prompt) {
  Serial.println();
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
    Serial.println();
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
  Serial.println();
  Serial.print("--- ");
  Serial.print(label);
  Serial.println(" ---");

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
  Serial.println("----------------------------");
}

void setup() {
  Serial.begin(9600);
  delay(1000);
  sensor.begin();

  if (!sensor.isConnected()) {
    Serial.println("Force Sensor not found.");
    while (true) {}
  }

  Serial.println();
  Serial.println("=== Force Sensor Calibration Example ===");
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
  Serial.println();
  Serial.println("Zero calibration requested. Waiting for the board...");
  waitForBoardReady();
  Serial.println("Zero calibration complete.");

  // 4. Apply a known mass, convert it to newtons, and request span calibration.
  waitForEnter("Place a steady known mass on the sensor before continuing.");
  float massGrams = readMassGrams();
  float knownForceN = massGrams * GramsToNewtons;
  Serial.println();
  Serial.print("Using ");
  Serial.print(massGrams, 3);
  Serial.print(" g = ");
  Serial.print(knownForceN, 3);
  Serial.println(" N for span calibration.");

  if (!sensor.performSpanCalibration(knownForceN)) {
    Serial.println("Could not request span calibration.");
    while (true) {}
  }
  Serial.println();
  Serial.println("Span calibration requested. Keep the load steady while waiting...");
  waitForBoardReady();
  Serial.println("Span calibration complete.");

  // 5. Read the calibration values calculated by the board.
  SenseKitForceSensor::CalibrationValues calibration;
  if (!sensor.getCalibrationValues(&calibration)) {
    Serial.println("Could not read calibration values.");
    while (true) {}
  }

  Serial.println();
  Serial.println("--- Calibration Values ---");
  Serial.print("Span calibration valid: ");
  Serial.println(calibration.isSpanCalibrationValid ? "yes" : "no");
  Serial.print("Slope (N/V): ");
  Serial.println(calibration.slopeNPerV, 6);
  Serial.print("Offset (N): ");
  Serial.println(calibration.offsetN, 6);
  Serial.print("Zero reference (V): ");
  Serial.println(calibration.zeroReferenceV, 6);
  Serial.println("--------------------------");

  // 6-7. Read raw values again and convert with the retrieved calibration.
  printRawAndConvertedForce("After calibration", calibration);
}

void loop() {
  Serial.println();
  Serial.println("--- Calibrated Force Reading ---");

  float forceN;
  if (sensor.getFormattedValues(&forceN)) {
    Serial.print("Calibrated formatted force (N): ");
    Serial.println(forceN, 3);
  }

  Serial.println("-------------------------------");
  delay(500);
}
