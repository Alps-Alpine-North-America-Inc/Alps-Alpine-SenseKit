/*

    SenseKitResistivePositionSensor.h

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


#ifndef SENSEKITRESISTIVEPOSITIONSENSOR_H
#define SENSEKITRESISTIVEPOSITIONSENSOR_H


#include <Arduino.h>
#include <Wire.h>

#include "SenseKitBoard.h"


/**
 * @brief class for interacting with the Alps Alpine Resistive Position Sensor Board (Qwiic) with either supported sensor population variant
 *
 */
class SenseKitResistivePositionSensor : public SenseKitBoard {


public:

    enum SensorVariant : uint8_t {
        VariantA = 1,
        VariantB = 2
    };

    enum I2CAddress : uint8_t {
        VariantBDefaultI2CAddress    = 0x58,
        VariantBAlternateI2CAddress1 = 0x59,
        VariantBAlternateI2CAddress2 = 0x5A,
        VariantBAlternateI2CAddress3 = 0x5B,
        VariantADefaultI2CAddress    = 0x5C,
        VariantAAlternateI2CAddress1 = 0x5D,
        VariantAAlternateI2CAddress2 = 0x5E,
        VariantAAlternateI2CAddress3 = 0x5F
    };

    static constexpr uint8_t  VariantADeviceID           = 0x06;
    static constexpr uint8_t  VariantBDeviceID           = 0x0B;
    static constexpr size_t   FormattedDataBytes         = 2;
    static constexpr size_t   RawDataBytes               = 2;
    static constexpr uint16_t AngleReadFailed            = 0xFFFF;
    static constexpr uint16_t RawPositionFailed          = 0xFFFF;

    /**
     * @brief constructor
     *
     * @param variant expected board population variant. Uses that variant's default I2C address.
     * @param wire I2C bus instance to use.
     */
    SenseKitResistivePositionSensor(SensorVariant variant, TwoWire& wire = Wire);

    /**
     * @brief constructor
     *
     * @param variant expected board population variant.
     * @param i2cAddress I2C address of the board.
     * @param wire I2C bus instance to use.
     */
    SenseKitResistivePositionSensor(SensorVariant variant,
                                    I2CAddress i2cAddress,
                                    TwoWire& wire = Wire);

    /**
     * @brief destroy the SenseKitResistivePositionSensor object
     *
     */
    ~SenseKitResistivePositionSensor() override = default;

    /**
     * @brief checks whether the connected device identifies as a supported Resistive Position Sensor board variant
     *
     * @return true if the device ID matches the configured Resistive Position Sensor board variant; false if the device ID request fails or the returned ID does not match the configured variant
     */
    bool isConnected(void);

    /**
     * @brief returns the configured board population variant
     *
     * @return the configured sensor variant
     */
    SensorVariant getVariant(void) const;

    /**
     * @brief requests formatted resistive position sensor values from the device
     *
     * @param angleDegrees  will be filled with the angle position reading in degrees, or AngleReadFailed if the method fails
     *                      Variant A reports 0 to 260 degrees and Variant B reports 0 to 320 degrees
     * @return true if the request and read completed successfully; false if angleDegrees is invalid or the request, read, or decode fails
     */
    bool getFormattedValues(uint16_t* angleDegrees);

    /**
     * @brief requests the angle position reading from the device
     *
     * @return angle position reading in degrees, or AngleReadFailed if the request fails. Variant A reports 0 to 260 degrees and Variant B reports 0 to 320 degrees
     */
    uint16_t getAngle(void);

    /**
     * @brief requests raw resistive position sensor values from the device
     *
     * @param positionReading   will be filled with the raw position reading, or RawPositionFailed if the method fails
     * @return true if the request and read completed successfully; false if positionReading is invalid or the request, read, or decode fails
     */
    bool getRawValues(uint16_t* positionReading);

    /**
     * @brief requests the raw position reading from the device
     *
     * @return raw position reading, or RawPositionFailed if the request fails
     */
    uint16_t getRawPosition(void);

protected:

    SensorVariant _variant;

};


#endif /* SENSEKITRESISTIVEPOSITIONSENSOR_H */
