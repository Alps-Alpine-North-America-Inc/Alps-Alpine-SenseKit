/*

    SenseKitThumbPointer.cpp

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

#include "SenseKitProtocol.h"
#include "SenseKitThumbPointer.h"


/**
 * @brief public methods
 *
 */

/**
 * @brief constructor
 *
 */
SenseKitThumbPointer::SenseKitThumbPointer(uint8_t i2cAddress, TwoWire& wire)
    : SenseKitBoard(i2cAddress, wire)
{
}

/**
 * @brief checks whether the connected device identifies as a ThumbPointer HMI board
 *
 * @return true     true if the device ID matches the ThumbPointer HMI board
 * @return false    false if the device ID request fails or the returned ID does not match
 */
bool SenseKitThumbPointer::isConnected(void) {
    uint8_t deviceID = 0;

    bool success = this->getDeviceID(&deviceID);

    if (success == false) {
        return false;
    }

    return (deviceID == DeviceID);
}

/**
 * @brief requests formatted ThumbPointer values from the device
 *
 * @param formattedXAxis    will be filled with the formatted X axis reading
 * @param formattedYAxis    will be filled with the formatted Y axis reading
 * @param switchPressed     will be filled with SwitchNotPressed or SwitchPressed
 * @return true             true if the request and read completed successfully
 * @return false            false if the request, read, or decode fails
 */
bool SenseKitThumbPointer::getFormattedValues(float* formattedXAxis, float* formattedYAxis, uint8_t* switchPressed) {
    if ((formattedXAxis == nullptr) || (formattedYAxis == nullptr) || (switchPressed == nullptr)) {
        return false;
    }

    *formattedXAxis = FormattedPositionFailed;
    *formattedYAxis = FormattedPositionFailed;
    *switchPressed = SwitchStateFailed;

    uint8_t buffer[FormattedDataBytes];
    size_t numOfBytesRead = 0;
    float formattedXAxisRead = FormattedPositionFailed;
    float formattedYAxisRead = FormattedPositionFailed;

    bool success = this->getFormattedData(FormattedDataBytes, buffer, sizeof(buffer), &numOfBytesRead);

    if (success == false) {
        return false;
    }

    if (numOfBytesRead != FormattedDataBytes) {
        return false;
    }

    success = readFloatLittleEndian(&buffer[0], &formattedXAxisRead);

    if (success == false) {
        return false;
    }

    success = readFloatLittleEndian(&buffer[4], &formattedYAxisRead);

    if (success == false) {
        return false;
    }

    *formattedXAxis = formattedXAxisRead;
    *formattedYAxis = formattedYAxisRead;
    *switchPressed = buffer[8];

    return true;
}

/**
 * @brief requests formatted ThumbPointer values from the device
 *
 * @note formatted float values assume a 32-bit float representation on the target platform
 *
 * @param values    will be filled with the formatted ThumbPointer values
 * @return true     true if the request and read completed successfully
 * @return false    false if the request, read, or decode fails
 */
bool SenseKitThumbPointer::getFormattedValues(FormattedValues* values) {
    if (values == nullptr) {
        return false;
    }

    values->formattedXAxis = FormattedPositionFailed;
    values->formattedYAxis = FormattedPositionFailed;
    values->switchPressed = SwitchStateFailed;

    return this->getFormattedValues(&values->formattedXAxis, &values->formattedYAxis, &values->switchPressed);
}

/**
 * @brief requests the formatted X axis position from the device
 *
 * @return formatted X axis reading, or FormattedPositionFailed if the request fails
 */
float SenseKitThumbPointer::getFormattedXPosition(void) {
    float formattedXAxis = FormattedPositionFailed;
    float formattedYAxis = FormattedPositionFailed;
    uint8_t switchPressed = SwitchStateFailed;

    bool success = this->getFormattedValues(&formattedXAxis, &formattedYAxis, &switchPressed);

    if (success == false) {
        return FormattedPositionFailed;
    }

    return formattedXAxis;
}

/**
 * @brief requests the formatted Y axis position from the device
 *
 * @return formatted Y axis reading, or FormattedPositionFailed if the request fails
 */
float SenseKitThumbPointer::getFormattedYPosition(void) {
    float formattedXAxis = FormattedPositionFailed;
    float formattedYAxis = FormattedPositionFailed;
    uint8_t switchPressed = SwitchStateFailed;

    bool success = this->getFormattedValues(&formattedXAxis, &formattedYAxis, &switchPressed);

    if (success == false) {
        return FormattedPositionFailed;
    }

    return formattedYAxis;
}

/**
 * @brief requests the formatted switch pressed state from the device
 *
 * @return SwitchNotPressed, SwitchPressed, or SwitchStateFailed if the request fails
 */
uint8_t SenseKitThumbPointer::getFormattedSwitchPressed(void) {
    float formattedXAxis = FormattedPositionFailed;
    float formattedYAxis = FormattedPositionFailed;
    uint8_t switchPressed = SwitchStateFailed;

    bool success = this->getFormattedValues(&formattedXAxis, &formattedYAxis, &switchPressed);

    if (success == false) {
        return SwitchStateFailed;
    }

    return switchPressed;
}

/**
 * @brief requests raw ThumbPointer values from the device
 *
 * @param rawXAxis          will be filled with the raw X axis reading
 * @param rawYAxis          will be filled with the raw Y axis reading
 * @param rawSwitchPressed  will be filled with SwitchNotPressed or SwitchPressed
 * @return true             true if the request and read completed successfully
 * @return false            false if the request, read, or decode fails
 */
bool SenseKitThumbPointer::getRawValues(uint16_t* rawXAxis, uint16_t* rawYAxis, uint8_t* rawSwitchPressed) {
    if ((rawXAxis == nullptr) || (rawYAxis == nullptr) || (rawSwitchPressed == nullptr)) {
        return false;
    }

    *rawXAxis = RawPositionFailed;
    *rawYAxis = RawPositionFailed;
    *rawSwitchPressed = SwitchStateFailed;

    uint8_t buffer[RawDataBytes];
    size_t numOfBytesRead = 0;
    uint16_t rawXAxisRead = RawPositionFailed;
    uint16_t rawYAxisRead = RawPositionFailed;

    bool success = this->getRawData(RawDataBytes, buffer, sizeof(buffer), &numOfBytesRead);

    if (success == false) {
        return false;
    }

    if (numOfBytesRead != RawDataBytes) {
        return false;
    }

    success = readUint16LittleEndian(&buffer[0], &rawXAxisRead);

    if (success == false) {
        return false;
    }

    success = readUint16LittleEndian(&buffer[2], &rawYAxisRead);

    if (success == false) {
        return false;
    }

    *rawXAxis = rawXAxisRead;
    *rawYAxis = rawYAxisRead;
    *rawSwitchPressed = buffer[4];

    return true;
}

/**
 * @brief requests raw ThumbPointer values from the device
 *
 * @param values    will be filled with the raw ThumbPointer values
 * @return true     true if the request and read completed successfully
 * @return false    false if the request, read, or decode fails
 */
bool SenseKitThumbPointer::getRawValues(RawValues* values) {
    if (values == nullptr) {
        return false;
    }

    values->rawXAxis = RawPositionFailed;
    values->rawYAxis = RawPositionFailed;
    values->rawSwitchPressed = SwitchStateFailed;

    return this->getRawValues(&values->rawXAxis, &values->rawYAxis, &values->rawSwitchPressed);
}

/**
 * @brief requests the raw X axis position from the device
 *
 * @return raw X axis reading, or RawPositionFailed if the request fails
 */
uint16_t SenseKitThumbPointer::getRawXPosition(void) {
    uint16_t rawXAxis = RawPositionFailed;
    uint16_t rawYAxis = RawPositionFailed;
    uint8_t rawSwitchPressed = SwitchStateFailed;

    bool success = this->getRawValues(&rawXAxis, &rawYAxis, &rawSwitchPressed);

    if (success == false) {
        return RawPositionFailed;
    }

    return rawXAxis;
}

/**
 * @brief requests the raw Y axis position from the device
 *
 * @return raw Y axis reading, or RawPositionFailed if the request fails
 */
uint16_t SenseKitThumbPointer::getRawYPosition(void) {
    uint16_t rawXAxis = RawPositionFailed;
    uint16_t rawYAxis = RawPositionFailed;
    uint8_t rawSwitchPressed = SwitchStateFailed;

    bool success = this->getRawValues(&rawXAxis, &rawYAxis, &rawSwitchPressed);

    if (success == false) {
        return RawPositionFailed;
    }

    return rawYAxis;
}

/**
 * @brief requests the raw switch pressed state from the device
 *
 * @return SwitchNotPressed, SwitchPressed, or SwitchStateFailed if the request fails
 */
uint8_t SenseKitThumbPointer::getRawSwitchPressed(void) {
    uint16_t rawXAxis = RawPositionFailed;
    uint16_t rawYAxis = RawPositionFailed;
    uint8_t rawSwitchPressed = SwitchStateFailed;

    bool success = this->getRawValues(&rawXAxis, &rawYAxis, &rawSwitchPressed);

    if (success == false) {
        return SwitchStateFailed;
    }

    return rawSwitchPressed;
}

/**
 * @brief requests the device to perform built-in center calibration
 *
 * @return true     true if the request was written successfully
 * @return false    false if the write fails
 */
bool SenseKitThumbPointer::performBuiltInCalibration(void) {
    return this->requestOperation(SenseKitProtocolPerformCalibration);
}
