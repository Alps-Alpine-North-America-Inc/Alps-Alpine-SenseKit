/*

    SenseKitBoard.cpp

    Base layer class for interacting with Alps Alpine Qwiic Connect Modules. This class is intended to be inherited by application specific classes for each kind of sensor or HMI device.

    Created 10 June 2026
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

#include "SenseKitBoard.h"
#include "SenseKitProtocol.h"


/**
 * @brief public methods
 *
 */

/**
 * @brief constructor
 *
 */
SenseKitBoard::SenseKitBoard(uint8_t i2cAddress)
    : SenseKitBoard(Wire, i2cAddress)
{
}

/**
 * @brief constructor
 *
 */
SenseKitBoard::SenseKitBoard(TwoWire& wire, uint8_t i2cAddress)
    : _i2cAddress(i2cAddress),
      _wire(&wire)
{
}

/**
 * @brief initializes the I2C bus used by this board
 *
 */
void SenseKitBoard::begin(void) {
    this->_wire->begin();

#if defined(WIRE_HAS_TIMEOUT)
    this->_wire->setWireTimeout();
#endif /* WIRE_HAS_TIMEOUT */
}

/**
 * @brief requests formatted data from the device and fills the provided buffer
 *
 * @param numOfBytesToRequest   number of bytes to request from the device
 * @param buffer                buffer to fill with returned data
 * @param bufferSize            size of buffer
 * @param numOfBytesRead        actual number of bytes read. may differ from numOfBytesToRequest
 * @return true if the request and read completed successfully; false if the request or read fails
 */
bool SenseKitBoard::getFormattedData(size_t numOfBytesToRequest, uint8_t* buffer, size_t bufferSize, size_t* numOfBytesRead) {
    return this->requestData(SenseKitProtocolGetFormattedValues, numOfBytesToRequest, buffer, bufferSize, numOfBytesRead);
}

/**
 * @brief requests raw data from the device and fills the provided buffer
 *
 * @param numOfBytesToRequest   number of bytes to request from the device
 * @param buffer                buffer to fill with returned data
 * @param bufferSize            size of buffer
 * @param numOfBytesRead        actual number of bytes read. may differ from numOfBytesToRequest
 * @return true if the request and read completed successfully; false if the request or read fails
 */
bool SenseKitBoard::getRawData(size_t numOfBytesToRequest, uint8_t* buffer, size_t bufferSize, size_t* numOfBytesRead) {
    return this->requestData(SenseKitProtocolGetRawValues, numOfBytesToRequest, buffer, bufferSize, numOfBytesRead);
}

/**
 * @brief requests the data ready byte from the device
 *
 * @param dataReadyByte     will be filled with the returned data ready byte, or DataReadyFailed if the request fails
 * @return true if the request and read completed successfully; false if the request or read fails
 */
bool SenseKitBoard::getDataReady(uint8_t* dataReadyByte) {
    if (dataReadyByte == nullptr) {
        return false;
    }

    *dataReadyByte = DataReadyFailed;

    uint8_t response[1];
    size_t numOfBytesToRequest = 1;
    size_t numOfBytesRead = 0;

    bool success = this->requestData(SenseKitProtocolGetDataReady, numOfBytesToRequest, response, sizeof(response), &numOfBytesRead);

    if (success == false) {
        return false;
    }

    *dataReadyByte = response[0];

    return true;
}

/**
 * @brief requests the firmware version from the device
 *
 * @param major     will be filled with the returned major version, or FirmwareVersionFailed if the request fails
 * @param minor     will be filled with the returned minor version, or FirmwareVersionFailed if the request fails
 * @return true if the request and read completed successfully; false if the request or read fails
 */
bool SenseKitBoard::getVersion(uint8_t* major, uint8_t* minor) {
    if ((major == nullptr) || (minor == nullptr)) {
        return false;
    }

    *major = FirmwareVersionFailed;
    *minor = FirmwareVersionFailed;

    uint8_t response[2];
    size_t numOfBytesToRequest = 2;
    size_t numOfBytesRead = 0;

    bool success = this->requestData(SenseKitProtocolGetFirmwareVersion, numOfBytesToRequest, response, sizeof(response), &numOfBytesRead);

    if (success == false) {
        return false;
    }

    *major = response[0];
    *minor = response[1];

    return true;
}

/**
 * @brief requests the firmware version from the device
 *
 * @param version   will be filled with the returned firmware version, or FirmwareVersionFailed values if the request fails
 * @return true if the request and read completed successfully; false if the request or read fails
 */
bool SenseKitBoard::getVersion(FirmwareVersion* version) {
    if (version == nullptr) {
        return false;
    }

    version->major = FirmwareVersionFailed;
    version->minor = FirmwareVersionFailed;

    return this->getVersion(&version->major, &version->minor);
}

/**
 * @brief requests the device to enter DFU mode
 *
 * @return true if the request was written successfully; false if the write fails
 */
bool SenseKitBoard::enterDFU(void) {
    return this->requestOperation(SenseKitProtocolEnterDFU);
}

/**
 * @brief protected methods
 *
 */

/**
 * @brief performs a request data transaction and fills the provided buffer
 *
 * @param requestDataMessage    request data message to send
 * @param numOfBytesToRequest   number of bytes to request from the device
 * @param buffer                buffer to fill with returned data
 * @param bufferSize            size of buffer
 * @param numOfBytesRead        actual number of bytes read. may differ from numOfBytesToRequest
 * @return true if the request and read completed successfully; false if the request or read fails
 */
bool SenseKitBoard::requestData(uint8_t requestDataMessage, size_t numOfBytesToRequest, uint8_t* buffer, size_t bufferSize, size_t* numOfBytesRead) {
    if ((buffer == nullptr) || (numOfBytesRead == nullptr) || (bufferSize == 0) || (numOfBytesToRequest == 0)) {
        return false;
    }

    *numOfBytesRead = 0;

    const uint8_t payload[] = { SenseKitProtocolRequestData, requestDataMessage };

    bool success = this->writeBytes(payload, sizeof(payload));

    if (success == false) {
        return false;
    }

    return this->readBytes(numOfBytesToRequest, buffer, bufferSize, numOfBytesRead);
}

/**
 * @brief performs a request operation transaction
 *
 * @param requestOperationMessage   request operation message to send
 * @return true if the request was written successfully; false if the write fails
 */
bool SenseKitBoard::requestOperation(uint8_t requestOperationMessage) {
    const uint8_t payload[] = { SenseKitProtocolRequestOperation, requestOperationMessage };

    return this->writeBytes(payload, sizeof(payload));
}

/**
 * @brief performs who am i request to get the device ID of a Qwiic connect module
 *
 * @param deviceID      will be filled with the returned device ID
 * @return true if successful; false if it fails at any point
 */
bool SenseKitBoard::getDeviceID(uint8_t* deviceID) {
    if (deviceID == nullptr) {
        return false;
    }

    uint8_t response[3];
    size_t numOfBytesToRequest = 3;
    size_t numOfBytesRead = 0;

    bool success = this->requestData(SenseKitProtocolWhoAmI, numOfBytesToRequest, response, sizeof(response), &numOfBytesRead);

    if (success == false) {
        return false;
    }

    if (response[0] == SenseKitProtocolRequestData) {
        if (response[1] == SenseKitProtocolWhoAmI) {
            *deviceID = response[2];
            return true;
        }
    }

    return false;
}

/**
 * @brief reads a little-endian float from the provided buffer
 *
 * @note this library assumes IEEE 754 32-bit float values when decoding formatted float data
 *
 * @param buffer    buffer containing at least 4 bytes
 * @param value     will be filled with the decoded float value
 * @return true if the value was decoded successfully; false if parameters are invalid or size of float isn't 4 bytes
 */
bool SenseKitBoard::readFloatLittleEndian(const uint8_t* buffer, float* value) {
    if ((buffer == nullptr) || (value == nullptr)) {
        return false;
    }

    uint32_t rawValue = (uint32_t)buffer[0]
                      | ((uint32_t)buffer[1] << 8)
                      | ((uint32_t)buffer[2] << 16)
                      | ((uint32_t)buffer[3] << 24);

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
 * @return true if the value was decoded successfully; false if parameters are invalid
 */
bool SenseKitBoard::readUint16LittleEndian(const uint8_t* buffer, uint16_t* value) {
    if ((buffer == nullptr) || (value == nullptr)) {
        return false;
    }

    *value = (uint16_t)buffer[0] | ((uint16_t)buffer[1] << 8);

    return true;
}

/**
 * @brief writes a float to a buffer in little-endian IEEE 754 format
 *
 * @param value     value to encode
 * @param buffer    buffer containing at least 4 bytes
 * @return true if the value was encoded successfully; false if buffer is invalid or size of float isn't 4 bytes
 */
bool SenseKitBoard::writeFloatLittleEndian(float value, uint8_t* buffer) {
    if ((buffer == nullptr) || (sizeof(float) != sizeof(uint32_t))) {
        return false;
    }

    uint32_t rawValue = 0;
    memcpy(&rawValue, &value, sizeof(rawValue));

    buffer[0] = (uint8_t)(rawValue & 0xFF);
    buffer[1] = (uint8_t)((rawValue >> 8) & 0xFF);
    buffer[2] = (uint8_t)((rawValue >> 16) & 0xFF);
    buffer[3] = (uint8_t)((rawValue >> 24) & 0xFF);

    return true;
}

/**
 * @brief writes data to I2C device at address given in constructor
 *
 * @param buffer        uint8_t array of data to write
 * @param bufferSize    length of data to write
 * @return true if write was successful; false if transmission was unsuccessful or written bytes does not equal length
 */
bool SenseKitBoard::writeBytes(const uint8_t* buffer, size_t bufferSize) {
    if ((buffer == nullptr) || (bufferSize == 0)) {
        return false;
    }

    this->_wire->beginTransmission(this->_i2cAddress);
    size_t bytesWritten = this->_wire->write(buffer, bufferSize);
    uint8_t status = this->_wire->endTransmission();

    /* status will be 0 if the transmission was successful */
    if (status != 0) {
        return false;
    }

    /* check that all bytes were written successfully, if not then consider failed */
    if (bytesWritten != bufferSize) {
        return false;
    }

    return true;
}

/**
 * @brief reads requested number of bytes from I2C device at address given in constructor
 *
 * @param numOfBytesToRequest   number of bytes to request to read from I2C device
 * @param buffer                uint8_t array that will be filled with read data. should be at least size of numOfBytesToRequest
 * @param bufferSize            size of buffer
 * @param numOfBytesRead        actual number of bytes read. may differ from numOfBytesToRequest
 *
 * @return true if read completed successfully; false if parameters are invalid, the request fails, a timeout occurs, or the expected number of bytes is not read
 */
bool SenseKitBoard::readBytes(size_t numOfBytesToRequest, uint8_t* buffer, size_t bufferSize, size_t* numOfBytesRead) {
    if ((buffer == nullptr) || (numOfBytesRead == nullptr) || (bufferSize == 0) || (numOfBytesToRequest == 0)) {
        return false;
    }

    *numOfBytesRead = 0;

    if (numOfBytesToRequest > bufferSize) {
        return false;
    }

#if defined(WIRE_HAS_TIMEOUT)
    this->_wire->clearWireTimeoutFlag();
#endif /* WIRE_HAS_TIMEOUT */

    size_t bytesToRead = this->_wire->requestFrom(this->_i2cAddress, (int)numOfBytesToRequest);

#if defined(WIRE_HAS_TIMEOUT)
    if (bytesToRead == 0) {
        if (this->_wire->getWireTimeoutFlag()) {
            return false;
        }
    }
#endif /* WIRE_HAS_TIMEOUT */

    /* bytes to be read and bytes requested to be read are different so return failure */
    if (bytesToRead != numOfBytesToRequest) {
        return false;
    }

    if (bytesToRead > bufferSize) {
        return false;
    }

    /* read data while it's available and fill into data array */
    while (this->_wire->available() && (*numOfBytesRead < numOfBytesToRequest)) {
        int byteRead = this->_wire->read();

        /* check if no more bytes are available to be read */
        if (byteRead < 0) {
            break;
        }

        buffer[(*numOfBytesRead)++] = (uint8_t)byteRead;
    }

    /* return if the correct amount of data was read */
    return (*numOfBytesRead == numOfBytesToRequest);
}
