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

#include "SenseKitForceSensor.h"
#include "SenseKitProtocol.h"

#include <math.h>


/**
 * @brief public methods
 *
 */

/**
 * @brief constructor
 *
 */
SenseKitForceSensor::SenseKitForceSensor(TwoWire& wire)
    : SenseKitForceSensor(wire, DefaultI2CAddress)
{
}

/**
 * @brief constructor
 *
 */
SenseKitForceSensor::SenseKitForceSensor(TwoWire& wire, I2CAddress i2cAddress)
    : SenseKitBoard(wire, (uint8_t)i2cAddress)
{
}

/**
 * @brief checks whether the connected device identifies as a Force Sensor board
 *
 * @return true if the device ID matches the Force Sensor board; false if the device ID request fails or the returned ID does not match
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
 * @param forceN    will be filled with the force reading in newtons, or ForceFailed if method fails
 * @return true if the request and read completed successfully; false if forceN is invalid or the request, read, or decode fails
 */
bool SenseKitForceSensor::getFormattedValues(float* forceN) {
    if (forceN == nullptr) {
        return false;
    }

    *forceN = ForceFailed;

    uint8_t buffer[FormattedDataBytes];
    size_t numOfBytesRead = 0;
    float forceNRead = ForceFailed;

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
 * @return force reading in newtons, or ForceFailed if the request fails
 */
float SenseKitForceSensor::getForce(void) {
    float forceN = ForceFailed;

    bool success = this->getFormattedValues(&forceN);

    if (success == false) {
        return ForceFailed;
    }

    return forceN;
}

/**
 * @brief requests raw force sensor values from the device
 *
 * @param rawForceVoltageV   will be filled with the zero-offset-adjusted amplifier reading in volts, or RawForceFailed if method fails
 * @return true if the request and read completed successfully; false if rawForceVoltageV is invalid or the request, read, or decode fails
 */
bool SenseKitForceSensor::getRawValues(float* rawForceVoltageV) {
    if (rawForceVoltageV == nullptr) {
        return false;
    }

    *rawForceVoltageV = RawForceFailed;

    uint8_t buffer[RawDataBytes];
    size_t numOfBytesRead = 0;
    float rawForceVoltageVRead = RawForceFailed;

    bool success = this->getRawData(RawDataBytes, buffer, sizeof(buffer), &numOfBytesRead);

    if (success == false) {
        return false;
    }

    if (numOfBytesRead != RawDataBytes) {
        return false;
    }

    success = readFloatLittleEndian(buffer, &rawForceVoltageVRead);

    if (success == false) {
        return false;
    }

    *rawForceVoltageV = rawForceVoltageVRead;

    return true;
}

/**
 * @brief requests the raw force reading (analog value) from the device
 *
 * @return zero-offset-adjusted amplifier reading in volts, or RawForceFailed if the request fails
 */
float SenseKitForceSensor::getRawForce(void) {
    float rawForce = RawForceFailed;

    bool success = this->getRawValues(&rawForce);

    if (success == false) {
        return RawForceFailed;
    }

    return rawForce;
}

/**
 * @brief requests the calibration values currently used by the board
 *
 * @param values    will be filled with the current calibration values
 * @return true if the request and read completed successfully; false if values is invalid or the request, read, or decode fails
 */
bool SenseKitForceSensor::getCalibrationValues(CalibrationValues* values) {
    if (values == nullptr) {
        return false;
    }

    *values = CalibrationValues{};

    uint8_t buffer[CalibrationDataBytes];
    size_t numOfBytesRead = 0;
    bool success = this->requestData(SenseKitProtocolGetCalibrationValues, CalibrationDataBytes, buffer, sizeof(buffer), &numOfBytesRead);

    if ((success == false) || (numOfBytesRead != CalibrationDataBytes)) {
        return false;
    }

    success = readFloatLittleEndian(&buffer[0], &values->slopeNPerV);
    success = success && readFloatLittleEndian(&buffer[4], &values->offsetN);
    success = success && readFloatLittleEndian(&buffer[8], &values->zeroReferenceV);

    if (success == false) {
        *values = CalibrationValues{};
        return false;
    }

    if ((buffer[12] != 0x00) && (buffer[12] != 0x01)) {
        *values = CalibrationValues{};
        return false;
    }

    values->isSpanCalibrationValid = (buffer[12] == 0x01);
    return true;
}

/**
 * @brief requests zero calibration with the sensor unloaded and stationary
 *
 * @return true if the request was written successfully; false if the write fails
 */
bool SenseKitForceSensor::performZeroCalibration(void) {
    return this->requestOperation(PerformZeroCalibrationOperation);
}

/**
 * @brief requests span calibration using a steadily applied known force
 *
 * @param knownForceN    known applied force in newtons; must be finite and greater than zero
 * @return true if the request was written successfully; false if knownForceN is invalid or the write fails
 */
bool SenseKitForceSensor::performSpanCalibration(float knownForceN) {
    if ((!isfinite(knownForceN)) || (knownForceN <= 0.0f)) {
        return false;
    }

    uint8_t payload[6] = { SenseKitProtocolRequestOperation, PerformSpanCalibrationOperation, 0, 0, 0, 0 };

    if (writeFloatLittleEndian(knownForceN, &payload[2]) == false) {
        return false;
    }

    return this->writeBytes(payload, sizeof(payload));
}

/**
 * @brief sets externally saved calibration values for the board to use
 *
 * @param values    calibration values to apply; all float fields must be finite
 * @return true if the request was written successfully; false if values are invalid or the write fails
 */
bool SenseKitForceSensor::setCalibrationValues(const CalibrationValues& values) {
    if ((!isfinite(values.slopeNPerV)) || (!isfinite(values.offsetN)) || (!isfinite(values.zeroReferenceV))) {
        return false;
    }

    uint8_t payload[15] = { SenseKitProtocolRequestOperation, SetCalibrationValuesOperation };
    bool success = writeFloatLittleEndian(values.slopeNPerV, &payload[2]);
    success = success && writeFloatLittleEndian(values.offsetN, &payload[6]);
    success = success && writeFloatLittleEndian(values.zeroReferenceV, &payload[10]);

    if (success == false) {
        return false;
    }

    payload[14] = values.isSpanCalibrationValid ? 0x01 : 0x00;
    return this->writeBytes(payload, sizeof(payload));
}
