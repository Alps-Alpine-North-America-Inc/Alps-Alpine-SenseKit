/*

    DualSwitchingMagneticSensor.ino

    Example for reading formatted pole detection and raw, active-low switch outputs.

    Created 23 July 2026
    By Stone Maguire

    https://alps-alpine-north-america-inc.github.io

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

/**
 *
 * These boards use Wire1 for the on-board Qwiic connect port
 *
 *
 */
#if defined(ARDUINO_UNOR4_WIFI) || defined(ARDUINO_NANO_R4) || defined(ARDUINO_UNO_Q)
SenseKitDualSwitchingMagneticSensor sensor(SenseKitDualSwitchingMagneticSensor::DefaultI2CAddress, Wire1);
#else
SenseKitDualSwitchingMagneticSensor sensor;
#endif

void setup() {
  Serial.begin(9600);
  // Give the serial monitor time to connect after the board boots.
  delay(1000);
  sensor.begin();

  if (!sensor.isConnected()) {
    Serial.println("Dual Switching Magnetic Sensor not found.");
    while (true) {}
  }
}

void loop() {
  Serial.println();
  Serial.println("--- Magnetic Sensor Reading ---");

  SenseKitDualSwitchingMagneticSensor::DetectedMagneticPole pole;
  if (sensor.getFormattedValues(&pole)) {
    // The formatted value combines the switch outputs into one pole result.
    if (pole == SenseKitDualSwitchingMagneticSensor::SouthPoleDetected) {
      Serial.println("Formatted: south pole detected");
    } else if (pole == SenseKitDualSwitchingMagneticSensor::NorthPoleDetected) {
      Serial.println("Formatted: north pole detected");
    } else {
      Serial.println("Formatted: no pole detected");
    }
  }

  // Separate the formatted result from the raw switch-state group.
  Serial.println();
  SenseKitDualSwitchingMagneticSensor::RawValues raw;
  if (sensor.getRawValues(&raw)) {
    // The application notes define both raw switch outputs as active-low:
    // 0 means that switch detects its pole; 1 means it does not.
    Serial.print("Raw south switch: ");
    Serial.println(raw.southSwitchDetection == sensor.SwitchDetected ? "detected" : "not detected");
    Serial.print("Raw north switch: ");
    Serial.println(raw.northSwitchDetection == sensor.SwitchDetected ? "detected" : "not detected");
  }

  Serial.println("--------------------------------");
  delay(500);
}
