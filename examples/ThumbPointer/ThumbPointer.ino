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

/*

    ThumbPointer.ino

    Example for reading formatted and raw ThumbPointer values.

    Created 23 July 2026
    By Stone Maguire

    https://alps-alpine-north-america-inc.github.io

*/

#include <AlpsAlpineSenseKit.h>

/**
 *
 * These boards use Wire1 for the on-board Qwiic connect port
 *
 *
 */
#if defined(ARDUINO_UNOR4_WIFI) || defined(ARDUINO_NANO_R4) || defined(ARDUINO_UNO_Q)
SenseKitThumbPointer thumbPointer(Wire1);
#else
SenseKitThumbPointer thumbPointer;
#endif

void setup() {
  Serial.begin(9600);
  // Give the serial monitor time to connect after the board boots.
  delay(1000);
  thumbPointer.begin();

  if (!thumbPointer.isConnected()) {
    Serial.println("ThumbPointer not found.");
    while (true) {}
  }
}

void loop() {
  Serial.println();
  Serial.println("--- ThumbPointer Reading ---");

  SenseKitThumbPointer::FormattedValues formatted;
  if (thumbPointer.getFormattedValues(&formatted)) {
    // Formatted X and Y are normalized: -1 to 1, with 0 at the center.
    Serial.print("Formatted X, Y: ");
    Serial.print(formatted.formattedXAxis, 3);
    Serial.print(", ");
    Serial.print(formatted.formattedYAxis, 3);
    Serial.print("; pressed: ");
    Serial.println(formatted.switchPressed == thumbPointer.SwitchPressed ? "yes" : "no");
  }

  // Separate normalized, formatted values from raw pin readings.
  Serial.println();
  SenseKitThumbPointer::RawValues raw;
  if (thumbPointer.getRawValues(&raw)) {
    // X and Y are 12-bit analog pin readings (0-4095). The raw switch is
    // active-low: 0 is pressed and 1 is not pressed.
    // Convert each axis from 0-4095 to the formatted -1.0 to 1.0 range.
    float calculatedFormattedX = raw.rawXAxis / 4095.0f * 2.0f - 1.0f;
    float calculatedFormattedY = raw.rawYAxis / 4095.0f * 2.0f - 1.0f;
    uint8_t calculatedSwitchPressed =
        (raw.rawSwitchPressed == 0) ? thumbPointer.SwitchPressed : thumbPointer.SwitchNotPressed;

    Serial.print("Raw X, Y: ");
    Serial.print(raw.rawXAxis);
    Serial.print(", ");
    Serial.print(raw.rawYAxis);
    Serial.print("; raw switch: ");
    Serial.println(raw.rawSwitchPressed == 0 ? "pressed" : "not pressed");

    Serial.print("Calculated formatted X, Y: ");
    Serial.print(calculatedFormattedX, 3);
    Serial.print(", ");
    Serial.print(calculatedFormattedY, 3);
    Serial.print("; pressed: ");
    Serial.println(calculatedSwitchPressed == thumbPointer.SwitchPressed ? "yes" : "no");
  }

  Serial.println("----------------------------");
  delay(500);
}
