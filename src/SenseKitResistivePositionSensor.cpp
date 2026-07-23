/*

    SenseKitResistivePositionSensor.cpp

    Class for interacting with the Alps Alpine Resistive Position Sensor Board (Qwiic).

    Created 2 July 2026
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


#include "SenseKitResistivePositionSensor.h"


/**
 * @brief public methods
 *
 */

/**
 * @brief constructor
 *
 */
SenseKitResistivePositionSensor::SenseKitResistivePositionSensor(SensorVariant variant, TwoWire& wire)
    : SenseKitResistivePositionSensor(variant,
                                      (variant == VariantA) ? VariantADefaultI2CAddress : VariantBDefaultI2CAddress,
                                      wire)
{
}

/**
 * @brief constructor
 *
 */
SenseKitResistivePositionSensor::SenseKitResistivePositionSensor(SensorVariant variant,
                                                                 I2CAddress i2cAddress,
                                                                 TwoWire& wire)
    : SenseKitBoard((uint8_t)i2cAddress, wire),
      _variant(variant)
{
}

/**
 * @brief checks whether the connected device identifies as a supported Resistive Position Sensor board variant
 *
 * @return true if the device ID matches the configured Resistive Position Sensor board variant; false if the device ID request fails or the returned ID does not match the configured variant
 */
bool SenseKitResistivePositionSensor::isConnected(void) {
    uint8_t deviceID = 0;

    bool success = this->getDeviceID(&deviceID);

    if (success == false) {
        return false;
    }

    if (this->_variant == VariantA) {
        return (deviceID == VariantADeviceID);
    }

    return (deviceID == VariantBDeviceID);
}

/**
 * @brief returns the configured board population variant
 *
 * @return the configured sensor variant
 */
SenseKitResistivePositionSensor::SensorVariant SenseKitResistivePositionSensor::getVariant(void) const {
    return this->_variant;
}

/**
 * @brief requests formatted resistive position sensor values from the device
 *
 * @param angleDegrees  will be filled with the angle position reading in degrees, or AngleReadFailed if method fails
 * @return true if the request and read completed successfully; false if angleDegrees is invalid or the request, read, or decode fails
 */
bool SenseKitResistivePositionSensor::getFormattedValues(uint16_t* angleDegrees) {
    if (angleDegrees == nullptr) {
        return false;
    }

    *angleDegrees = AngleReadFailed;

    uint8_t buffer[FormattedDataBytes];
    size_t numOfBytesRead = 0;
    uint16_t angleDegreesRead = AngleReadFailed;

    bool success = this->getFormattedData(FormattedDataBytes, buffer, sizeof(buffer), &numOfBytesRead);

    if (success == false) {
        return false;
    }

    if (numOfBytesRead != FormattedDataBytes) {
        return false;
    }

    success = readUint16LittleEndian(buffer, &angleDegreesRead);

    if (success == false) {
        return false;
    }

    *angleDegrees = angleDegreesRead;

    return true;
}

/**
 * @brief requests the angle position reading from the device
 *
 * @return angle position reading in degrees, or AngleReadFailed if the request fails
 */
uint16_t SenseKitResistivePositionSensor::getAngle(void) {
    uint16_t angleDegrees = AngleReadFailed;

    bool success = this->getFormattedValues(&angleDegrees);

    if (success == false) {
        return AngleReadFailed;
    }

    return angleDegrees;
}

/**
 * @brief requests raw resistive position sensor values from the device
 *
 * @param positionReading   will be filled with the raw position reading, or RawPositionFailed if method fails
 * @return true if the request and read completed successfully; false if positionReading is invalid or the request, read, or decode fails
 */
bool SenseKitResistivePositionSensor::getRawValues(uint16_t* positionReading) {
    if (positionReading == nullptr) {
        return false;
    }

    *positionReading = RawPositionFailed;

    uint8_t buffer[RawDataBytes];
    size_t numOfBytesRead = 0;
    uint16_t positionReadingRead = RawPositionFailed;

    bool success = this->getRawData(RawDataBytes, buffer, sizeof(buffer), &numOfBytesRead);

    if (success == false) {
        return false;
    }

    if (numOfBytesRead != RawDataBytes) {
        return false;
    }

    success = readUint16LittleEndian(buffer, &positionReadingRead);

    if (success == false) {
        return false;
    }

    *positionReading = positionReadingRead;

    return true;
}

/**
 * @brief requests the raw position reading from the device
 *
 * @return raw position reading, or RawPositionFailed if the request fails
 */
uint16_t SenseKitResistivePositionSensor::getRawPosition(void) {
    uint16_t positionReading = RawPositionFailed;

    bool success = this->getRawValues(&positionReading);

    if (success == false) {
        return RawPositionFailed;
    }

    return positionReading;
}
