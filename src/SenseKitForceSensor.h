/*

    SenseKitForceSensor.h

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


#ifndef SENSEKITFORCESENSOR_H
#define SENSEKITFORCESENSOR_H


#include <Arduino.h>
#include <Wire.h>

#include "SenseKitBoard.h"


/**
 * @brief class for interacting with the Alps Alpine Force Sensor Board (Qwiic)
 *
 */
class SenseKitForceSensor : public SenseKitBoard {


public:

    enum I2CAddress : uint8_t {
        DefaultI2CAddress   = 0x74,
        AlternateI2CAddress1 = 0x75,
        AlternateI2CAddress2 = 0x76,
        AlternateI2CAddress3 = 0x77
    };

    static constexpr uint8_t  DeviceID           = 0x05;
    static constexpr size_t   FormattedDataBytes = 4;
    static constexpr size_t   RawDataBytes       = 4;
    static constexpr size_t   CalibrationDataBytes = 13;
    static constexpr float    ForceFailed        = NAN;
    static constexpr float    RawForceFailed     = NAN;

    static constexpr uint8_t PerformZeroCalibrationOperation = 0x01;
    static constexpr uint8_t PerformSpanCalibrationOperation = 0x02;
    static constexpr uint8_t SetCalibrationValuesOperation   = 0x03;
    static constexpr uint8_t SenseKitProtocolGetCalibrationValues = 0x06;

    struct CalibrationValues {
        float slopeNPerV = NAN;
        float offsetN = NAN;
        float zeroReferenceV = NAN;
        bool isSpanCalibrationValid = false;
    };

    /**
     * @brief constructor
     *
     */
    SenseKitForceSensor(TwoWire& wire = Wire);

    /**
     * @brief constructor
     *
     * @param wire I2C bus instance to use.
     * @param i2cAddress I2C address of the board.
     */
    SenseKitForceSensor(TwoWire& wire, I2CAddress i2cAddress);

    /**
     * @brief destroy the SenseKitForceSensor object
     *
     */
    ~SenseKitForceSensor() override = default;

    /**
     * @brief checks whether the connected device identifies as a Force Sensor board
     *
     * @return true if the device ID matches the Force Sensor board; false if the device ID request fails or the returned ID does not match
     */
    bool isConnected(void);

    /**
     * @brief requests formatted force sensor values from the device
     *
     * @note formatted float values assume a 32-bit float representation on the target platform
     *
     * @param forceN    will be filled with the force reading in newtons, or ForceFailed if method fails
     * @return true if the request and read completed successfully; false if forceN is invalid or the request, read, or decode fails
     */
    bool getFormattedValues(float* forceN);

    /**
     * @brief requests the formatted force reading from the device
     *
     * @note formatted float values assume a 32-bit float representation on the target platform
     *
     * @return force reading in newtons, or ForceFailed if the request fails
     */
    float getForce(void);

    /**
     * @brief requests raw force sensor values from the device
     *
     * @param rawForceVoltageV   will be filled with the zero-offset-adjusted amplifier reading in volts, or RawForceFailed if method fails
     * @return true if the request and read completed successfully; false if rawForceVoltageV is invalid or the request, read, or decode fails
     */
    bool getRawValues(float* rawForceVoltageV);

    /**
     * @brief requests the raw force reading (analog value) from the device
     *
     * @return zero-offset-adjusted amplifier reading in volts, or RawForceFailed if the request fails
     */
    float getRawForce(void);

    /**
     * @brief requests the calibration values currently used by the board
     *
     * @param values    will be filled with the current calibration values
     * @return true if the request and read completed successfully; false if values is invalid or the request, read, or decode fails
     */
    bool getCalibrationValues(CalibrationValues* values);

    /**
     * @brief requests zero calibration with the sensor unloaded and stationary
     *
     * @note wait for getDataReady() to return 0x01 before sending another request. This clears span calibration.
     *
     * @return true if the request was written successfully; false if the write fails
     */
    bool performZeroCalibration(void);

    /**
     * @brief requests span calibration using a steadily applied known force
     *
     * @note call performZeroCalibration() first and wait for the board to become ready. The application note recommends 7 N to 10 N.
     *
     * @param knownForceN    known applied force in newtons; must be finite and greater than zero
     * @return true if the request was written successfully; false if knownForceN is invalid or the write fails
     */
    bool performSpanCalibration(float knownForceN);

    /**
     * @brief sets externally saved calibration values for the board to use
     *
     * @note wait for getDataReady() to return 0x01 before sending another request.
     *
     * @param values    calibration values to apply; all float fields must be finite
     * @return true if the request was written successfully; false if values are invalid or the write fails
     */
    bool setCalibrationValues(const CalibrationValues& values);

};


#endif /* SENSEKITFORCESENSOR_H */
