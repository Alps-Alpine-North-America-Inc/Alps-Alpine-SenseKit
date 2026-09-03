/*

    SenseKitDualSwitchingMagneticSensor.cpp

    Class for interacting with the Alps Alpine Dual Switching Magnetic Sensor Board (Qwiic).

    Created 6 July 2026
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


#include "SenseKitDualSwitchingMagneticSensor.h"


/**
 * @brief public methods
 *
 */

/**
 * @brief constructor
 *
 */
SenseKitDualSwitchingMagneticSensor::SenseKitDualSwitchingMagneticSensor(TwoWire& wire)
    : SenseKitDualSwitchingMagneticSensor(wire, DefaultI2CAddress)
{
}

/**
 * @brief constructor
 *
 */
SenseKitDualSwitchingMagneticSensor::SenseKitDualSwitchingMagneticSensor(TwoWire& wire, I2CAddress i2cAddress)
    : SenseKitBoard(wire, (uint8_t)i2cAddress)
{
}

/**
 * @brief checks whether the connected device identifies as a Dual Switching Magnetic Sensor board
 *
 * @return true if the device ID matches the Dual Switching Magnetic Sensor board; false if the device ID request fails or the returned ID does not match
 */
bool SenseKitDualSwitchingMagneticSensor::isConnected(void) {
    uint8_t deviceID = 0;

    bool success = this->getDeviceID(&deviceID);

    if (success == false) {
        return false;
    }

    return (deviceID == DeviceID);
}

/**
 * @brief requests formatted magnetic sensor values from the device
 *
 * @param detectedMagneticPole  will be filled with a DetectedMagneticPole value, or PoleDetectionFailed if the method fails
 * @return true if the request and read completed successfully; false if detectedMagneticPole is invalid or the request or read fails
 */
bool SenseKitDualSwitchingMagneticSensor::getFormattedValues(DetectedMagneticPole* detectedMagneticPole) {
    if (detectedMagneticPole == nullptr) {
        return false;
    }

    *detectedMagneticPole = PoleDetectionFailed;

    uint8_t buffer[FormattedDataBytes];
    size_t numOfBytesRead = 0;

    bool success = this->getFormattedData(FormattedDataBytes, buffer, sizeof(buffer), &numOfBytesRead);

    if (success == false) {
        return false;
    }

    if (numOfBytesRead != FormattedDataBytes) {
        return false;
    }

    *detectedMagneticPole = (DetectedMagneticPole)buffer[0];

    return true;
}

/**
 * @brief requests the detected magnetic pole from the device
 *
 * @return detected magnetic pole as a DetectedMagneticPole value, or PoleDetectionFailed if the request fails
 */
SenseKitDualSwitchingMagneticSensor::DetectedMagneticPole SenseKitDualSwitchingMagneticSensor::getDetectedMagneticPole(void) {
    DetectedMagneticPole detectedMagneticPole = PoleDetectionFailed;

    bool success = this->getFormattedValues(&detectedMagneticPole);

    if (success == false) {
        return PoleDetectionFailed;
    }

    return detectedMagneticPole;
}

/**
 * @brief requests raw magnetic sensor values from the device
 *
 * @param southSwitchDetection  will be filled with SwitchDetected or SwitchNotDetected, or SwitchReadFailed if the method fails
 * @param northSwitchDetection  will be filled with SwitchDetected or SwitchNotDetected, or SwitchReadFailed if the method fails
 * @return true if the request and read completed successfully; false if parameters are invalid or the request or read fails
 */
bool SenseKitDualSwitchingMagneticSensor::getRawValues(uint8_t* southSwitchDetection, uint8_t* northSwitchDetection) {
    if ((southSwitchDetection == nullptr) || (northSwitchDetection == nullptr)) {
        return false;
    }

    *southSwitchDetection = SwitchReadFailed;
    *northSwitchDetection = SwitchReadFailed;

    uint8_t buffer[RawDataBytes];
    size_t numOfBytesRead = 0;

    bool success = this->getRawData(RawDataBytes, buffer, sizeof(buffer), &numOfBytesRead);

    if (success == false) {
        return false;
    }

    if (numOfBytesRead != RawDataBytes) {
        return false;
    }

    *southSwitchDetection = buffer[0];
    *northSwitchDetection = buffer[1];

    return true;
}

/**
 * @brief requests raw magnetic sensor values from the device
 *
 * @param values    will be filled with the raw magnetic sensor values
 * @return true if the request and read completed successfully; false if parameters are invalid or the request or read fails
 */
bool SenseKitDualSwitchingMagneticSensor::getRawValues(RawValues* values) {
    if (values == nullptr) {
        return false;
    }

    values->southSwitchDetection = SwitchReadFailed;
    values->northSwitchDetection = SwitchReadFailed;

    return this->getRawValues(&values->southSwitchDetection, &values->northSwitchDetection);
}

/**
 * @brief requests the raw south switch detection value from the device
 *
 * @return true if the south switch detects a magnetic pole, false if not detected or the request fails
 */
bool SenseKitDualSwitchingMagneticSensor::getSouthSwitchDetection(void) {
    uint8_t southSwitchDetection = SwitchReadFailed;
    uint8_t northSwitchDetection = SwitchReadFailed;

    bool success = this->getRawValues(&southSwitchDetection, &northSwitchDetection);

    if (success == false) {
        return false;
    }

    return (southSwitchDetection == SwitchDetected);
}

/**
 * @brief requests the raw north switch detection value from the device
 *
 * @return true if the north switch detects a magnetic pole, false if not detected or the request fails
 */
bool SenseKitDualSwitchingMagneticSensor::getNorthSwitchDetection(void) {
    uint8_t southSwitchDetection = SwitchReadFailed;
    uint8_t northSwitchDetection = SwitchReadFailed;

    bool success = this->getRawValues(&southSwitchDetection, &northSwitchDetection);

    if (success == false) {
        return false;
    }

    return (northSwitchDetection == SwitchDetected);
}
