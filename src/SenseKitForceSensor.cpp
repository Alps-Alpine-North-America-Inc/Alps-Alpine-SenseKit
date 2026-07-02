/*

    SenseKitForceSensor.cpp

    Class for interacting with the Alps Alpine Force Sensor Board (Qwiic).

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


#include <string.h>

#include "SenseKitForceSensor.h"


/**
 * @brief public methods
 *
 */

/**
 * @brief constructor
 *
 */
SenseKitForceSensor::SenseKitForceSensor(uint8_t i2cAddress, TwoWire& wire)
    : SenseKitBoard(i2cAddress, wire)
{
}

/**
 * @brief checks whether the connected device identifies as a Force Sensor board
 *
 * @return true     true if the device ID matches the Force Sensor board
 * @return false    false if the device ID request fails or the returned ID does not match
 */
bool SenseKitForceSensor::isConnected(void) {
    uint8_t deviceID = 0;

    bool success = this->getDeviceID(&deviceID);

    if (success == false) {
        return false;
    }

    return (deviceID == DeviceID);
}

/**
 * @brief requests formatted force sensor values from the device
 *
 * @param forceN    will be filled with the force reading in newtons, or NAN if method fails
 * @return true     true if the request and read completed successfully
 * @return false    false if forceN is invalid or the request, read, or decode fails
 */
bool SenseKitForceSensor::getFormattedValues(float* forceN) {
    if (forceN == nullptr) {
        return false;
    }

    *forceN = NAN;

    uint8_t buffer[FormattedDataBytes];
    size_t numOfBytesRead = 0;
    float forceNRead = NAN;

    bool success = this->getFormattedData(FormattedDataBytes, buffer, sizeof(buffer), &numOfBytesRead);

    if (success == false) {
        return false;
    }

    if (numOfBytesRead != FormattedDataBytes) {
        return false;
    }

    success = readFloatLittleEndian(buffer, &forceNRead);

    if (success == false) {
        return false;
    }

    *forceN = forceNRead;

    return true;
}

/**
 * @brief requests the formatted force reading from the device
 *
 * @return force reading in newtons, or NAN if the request fails
 */
float SenseKitForceSensor::getForce(void) {
    float forceN = NAN;

    bool success = this->getFormattedValues(&forceN);

    if (success == false) {
        return NAN;
    }

    return forceN;
}

/**
 * @brief requests raw force sensor values from the device
 *
 * @param rawForceDifferential   will be filled with the raw force differential reading, or 0xFFFF if method fails
 * @return true                  true if the request and read completed successfully
 * @return false                 false if rawForceDifferential is invalid or the request, read, or decode fails
 */
bool SenseKitForceSensor::getRawValues(uint16_t* rawForceDifferential) {
    if (rawForceDifferential == nullptr) {
        return false;
    }

    *rawForceDifferential = 0xFFFF;

    uint8_t buffer[RawDataBytes];
    size_t numOfBytesRead = 0;
    uint16_t rawForceDifferentialRead = 0xFFFF;

    bool success = this->getRawData(RawDataBytes, buffer, sizeof(buffer), &numOfBytesRead);

    if (success == false) {
        return false;
    }

    if (numOfBytesRead != RawDataBytes) {
        return false;
    }

    success = readUint16LittleEndian(buffer, &rawForceDifferentialRead);

    if (success == false) {
        return false;
    }

    *rawForceDifferential = rawForceDifferentialRead;

    return true;
}

/**
 * @brief requests the raw force differential reading from the device
 *
 * @return raw force differential reading, or 0xFFFF if the request fails
 */
uint16_t SenseKitForceSensor::getRawForce(void) {
    uint16_t rawForceDifferential = 0xFFFF;

    bool success = this->getRawValues(&rawForceDifferential);

    if (success == false) {
        return 0xFFFF;
    }

    return rawForceDifferential;
}


/**
 * @brief private methods
 *
 */

/**
 * @brief reads a little-endian float from the provided buffer
 *
 * @param buffer    buffer containing at least 4 bytes
 * @param value     will be filled with the decoded float value
 * @return true     true if the value was decoded successfully
 * @return false    false if parameters are invalid or size of float isn't 4 bytes
 */
bool SenseKitForceSensor::readFloatLittleEndian(const uint8_t* buffer, float* value) {
    if ((buffer == nullptr) || (value == nullptr)) {
        return false;
    }

    uint32_t rawValue = (uint32_t)buffer[0]
                      | ((uint32_t)buffer[1] << 8)
                      | ((uint32_t)buffer[2] << 16)
                      | ((uint32_t)buffer[3] << 24);

    /* check that the size of a float will match the size of rawValue to avoid unpredicted behavior */
    if (sizeof(float) != sizeof(rawValue)) {
        return false;
    }

    memcpy(value, &rawValue, sizeof(*value));

    return true;
}

/**
 * @brief reads a little-endian uint16_t from the provided buffer
 *
 * @param buffer    buffer containing at least 2 bytes
 * @param value     will be filled with the decoded uint16_t value
 * @return true     true if the value was decoded successfully
 * @return false    false if parameters are invalid
 */
bool SenseKitForceSensor::readUint16LittleEndian(const uint8_t* buffer, uint16_t* value) {
    if ((buffer == nullptr) || (value == nullptr)) {
        return false;
    }

    *value = (uint16_t)buffer[0] | ((uint16_t)buffer[1] << 8);

    return true;
}
