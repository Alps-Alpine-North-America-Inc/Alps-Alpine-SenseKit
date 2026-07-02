/*

    SenseKitThumbPointer.h

    Class for interacting with the Alps Alpine ThumbPointer HMI Board (Qwiic).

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


#ifndef SENSEKITTHUMBPOINTER_H
#define SENSEKITTHUMBPOINTER_H


#include <Arduino.h>
#include <Wire.h>

#include "SenseKitBoard.h"


/**
 * @brief class for interacting with the Alps Alpine ThumbPointer HMI Board (Qwiic)
 *
 */
class SenseKitThumbPointer : public SenseKitBoard {


public:

    static constexpr uint8_t DefaultI2CAddress  = 0x62;
    static constexpr uint8_t DeviceID           = 0x01;
    static constexpr size_t  FormattedDataBytes = 9;
    static constexpr size_t  RawDataBytes       = 5;

    /**
     * @brief constructor
     *
     */
    SenseKitThumbPointer(uint8_t i2cAddress = DefaultI2CAddress, TwoWire& wire = Wire);

    /**
     * @brief destroy the SenseKitThumbPointer object
     *
     */
    ~SenseKitThumbPointer() override = default;

    /**
     * @brief checks whether the connected device identifies as a ThumbPointer HMI board
     *
     * @return true     true if the device ID matches the ThumbPointer HMI board
     * @return false    false if the device ID request fails or the returned ID does not match
     */
    bool isConnected(void);

    /**
     * @brief requests formatted ThumbPointer values from the device
     *
     * @param formattedXAxis    will be filled with the formatted X axis reading
     * @param formattedYAxis    will be filled with the formatted Y axis reading
     * @param switchPressed     will be filled with the switch pressed state
     * @return true             true if the request and read completed successfully
     * @return false            false if the request, read, or decode fails
     */
    bool getFormattedValues(float*   formattedXAxis,
                            float*   formattedYAxis,
                            uint8_t* switchPressed);

    /**
     * @brief requests the formatted X axis position from the device
     *
     * @return formatted X axis reading, or NAN if the request fails
     */
    float getFormattedXPosition(void);

    /**
     * @brief requests the formatted Y axis position from the device
     *
     * @return formatted Y axis reading, or NAN if the request fails
     */
    float getFormattedYPosition(void);

    /**
     * @brief requests the formatted switch pressed state from the device
     *
     * @return switch pressed state, or 0xFF if the request fails
     */
    uint8_t getFormattedSwitchPressed(void);

    /**
     * @brief requests raw ThumbPointer values from the device
     *
     * @param rawXAxis          will be filled with the raw X axis reading
     * @param rawYAxis          will be filled with the raw Y axis reading
     * @param rawSwitchPressed  will be filled with the raw switch state
     * @return true             true if the request and read completed successfully
     * @return false            false if the request, read, or decode fails
     */
    bool getRawValues(uint16_t* rawXAxis,
                      uint16_t* rawYAxis,
                      uint8_t*  rawSwitchPressed);

    /**
     * @brief requests the raw X axis position from the device
     *
     * @return raw X axis reading, or 0xFFFF if the request fails
     */
    uint16_t getRawXPosition(void);

    /**
     * @brief requests the raw Y axis position from the device
     *
     * @return raw Y axis reading, or 0xFFFF if the request fails
     */
    uint16_t getRawYPosition(void);

    /**
     * @brief requests the raw switch pressed state from the device
     *
     * @return raw switch state, or 0xFF if the request fails
     */
    uint8_t getRawSwitchPressed(void);

    /**
     * @brief requests the device to perform built-in center calibration
     *
     * @return true     true if the request was written successfully
     * @return false    false if the write fails
     */
    bool performBuiltInCalibration(void);


private:

    /**
     * @brief reads a little-endian float from the provided buffer
     *
     * @param buffer    buffer containing at least 4 bytes
     * @param value     will be filled with the decoded float value
     * @return true     true if the value was decoded successfully
     * @return false    false if parameters are invalid or size of float isn't 4 bytes
     */
    static bool readFloatLittleEndian(const uint8_t* buffer, float* value);

    /**
     * @brief reads a little-endian uint16_t from the provided buffer
     *
     * @param buffer    buffer containing at least 2 bytes
     * @param value     will be filled with the decoded uint16_t value
     * @return true     true if the value was decoded successfully
     * @return false    false if parameters are invalid
     */
    static bool readUint16LittleEndian(const uint8_t* buffer, uint16_t* value);
};


#endif /* SENSEKITTHUMBPOINTER_H */
