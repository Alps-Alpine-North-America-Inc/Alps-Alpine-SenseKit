/*

    SenseKitDualSwitchingMagneticSensor.h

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


#ifndef SENSEKITDUALSWITCHINGMAGNETICSENSOR_H
#define SENSEKITDUALSWITCHINGMAGNETICSENSOR_H


#include <Arduino.h>
#include <Wire.h>

#include "SenseKitBoard.h"


/**
 * @brief class for interacting with the Alps Alpine Dual Switching Magnetic Sensor Board (Qwiic)
 *
 */
class SenseKitDualSwitchingMagneticSensor : public SenseKitBoard {


public:

    enum I2CAddress : uint8_t {
        DefaultI2CAddress   = 0x20,
        AlternateI2CAddress1 = 0x21,
        AlternateI2CAddress2 = 0x22,
        AlternateI2CAddress3 = 0x23
    };

    static constexpr uint8_t DeviceID            = 0x0A;
    static constexpr size_t  FormattedDataBytes  = 1;
    static constexpr size_t  RawDataBytes        = 2;

    enum DetectedMagneticPole : uint8_t {
        NoPoleDetected      = 0x00,
        SouthPoleDetected   = 0x01,
        NorthPoleDetected   = 0x02,
        PoleDetectionFailed = 0xFF
    };

    /**
     * @note raw switch output values are active-low 
     * 
     */
    static constexpr uint8_t SwitchDetected      = 0x00;
    static constexpr uint8_t SwitchNotDetected   = 0x01;
    static constexpr uint8_t SwitchReadFailed    = 0xFF;

    struct RawValues {
        uint8_t southSwitchDetection = SwitchReadFailed;
        uint8_t northSwitchDetection = SwitchReadFailed;
    };

    /**
     * @brief constructor
     *
     */
    SenseKitDualSwitchingMagneticSensor(TwoWire& wire = Wire);

    /**
     * @brief constructor
     *
     * @param wire I2C bus instance to use.
     * @param i2cAddress I2C address of the board.
     */
    SenseKitDualSwitchingMagneticSensor(TwoWire& wire, I2CAddress i2cAddress);

    /**
     * @brief destroy the SenseKitDualSwitchingMagneticSensor object
     *
     */
    ~SenseKitDualSwitchingMagneticSensor() override = default;

    /**
     * @brief checks whether the connected device identifies as a Dual Switching Magnetic Sensor board
     *
     * @return true if the device ID matches the Dual Switching Magnetic Sensor board; false if the device ID request fails or the returned ID does not match
     */
    bool isConnected(void);

    /**
     * @brief requests formatted magnetic sensor values from the device
     *
     * @param detectedMagneticPole  will be filled with a DetectedMagneticPole value, or PoleDetectionFailed if the method fails
     * @return true if the request and read completed successfully; false if detectedMagneticPole is invalid or the request or read fails
     */
    bool getFormattedValues(DetectedMagneticPole* detectedMagneticPole);

    /**
     * @brief requests the detected magnetic pole from the device
     *
     * @return detected magnetic pole as a DetectedMagneticPole value, or PoleDetectionFailed if the request fails
     */
    DetectedMagneticPole getDetectedMagneticPole(void);

    /**
     * @brief requests raw magnetic sensor values from the device
     *
     * @param southSwitchDetection  will be filled with SwitchDetected or SwitchNotDetected, or SwitchReadFailed if the method fails
     * @param northSwitchDetection  will be filled with SwitchDetected or SwitchNotDetected, or SwitchReadFailed if the method fails
     * @return true if the request and read completed successfully; false if parameters are invalid or the request or read fails
     */
    bool getRawValues(uint8_t* southSwitchDetection, uint8_t* northSwitchDetection);

    /**
     * @brief requests raw magnetic sensor values from the device
     *
     * @param values    will be filled with the raw magnetic sensor values
     * @return true if the request and read completed successfully; false if parameters are invalid or the request or read fails
     */
    bool getRawValues(RawValues* values);

    /**
     * @brief requests the raw south switch detection value from the device
     *
     * @return true if the south switch detects a magnetic pole, false if not detected or the request fails
     */
    bool getSouthSwitchDetection(void);

    /**
     * @brief requests the raw north switch detection value from the device
     *
     * @return true if the north switch detects a magnetic pole, false if not detected or the request fails
     */
    bool getNorthSwitchDetection(void);
};


#endif /* SENSEKITDUALSWITCHINGMAGNETICSENSOR_H */
