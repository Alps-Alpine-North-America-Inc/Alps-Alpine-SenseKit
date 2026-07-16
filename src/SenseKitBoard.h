/*

    SenseKitBoard.h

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


#ifndef SENSEKITBOARD_H
#define SENSEKITBOARD_H


#include <Arduino.h>
#include <Wire.h>


/**
 * @brief base class for interacting with Alps Alpine Qwiic Connect Modules
 *
 */
class SenseKitBoard {


public:

    static constexpr uint8_t DataReadyFailed       = 0xFF;
    static constexpr uint8_t FirmwareVersionFailed = 0xFF;

    struct FirmwareVersion {
        uint8_t major = FirmwareVersionFailed;
        uint8_t minor = FirmwareVersionFailed;
    };

    /**
     * @brief constructor
     *
     */
    SenseKitBoard(uint8_t i2cAddress, TwoWire& wire = Wire);

    /**
     * @brief destroy the SenseKitBoard object
     * 
     */
    virtual ~SenseKitBoard() = default;

    /**
     * @brief initializes the I2C bus used by this board
     *
     */
    void begin(void);

    /**
     * @brief requests formatted data from the device and fills the provided buffer
     *
     * @param numOfBytesToRequest   number of bytes to request from the device
     * @param buffer                buffer to fill with returned data
     * @param bufferSize            size of buffer
     * @param numOfBytesRead        actual number of bytes read. may differ from numOfBytesToRequest
     * @return true                 true if the request and read completed successfully
     * @return false                false if the request or read fails
     */
    bool getFormattedData(size_t   numOfBytesToRequest,
                          uint8_t* buffer,
                          size_t   bufferSize,
                          size_t*  numOfBytesRead);

    /**
     * @brief requests raw data from the device and fills the provided buffer
     *
     * @param numOfBytesToRequest   number of bytes to request from the device
     * @param buffer                buffer to fill with returned data
     * @param bufferSize            size of buffer
     * @param numOfBytesRead        actual number of bytes read. may differ from numOfBytesToRequest
     * @return true                 true if the request and read completed successfully
     * @return false                false if the request or read fails
     */
    bool getRawData(size_t   numOfBytesToRequest,
                    uint8_t* buffer,
                    size_t   bufferSize,
                    size_t*  numOfBytesRead);

    /**
     * @brief requests the data ready byte from the device
     *
     * @param dataReadyByte     will be filled with the returned data ready byte, or DataReadyFailed if the request fails
     * @return true             true if the request and read completed successfully
     * @return false            false if the request or read fails
     */
    bool getDataReady(uint8_t* dataReadyByte);

    /**
     * @brief requests the firmware version from the device
     *
     * @param major     will be filled with the returned major version, or FirmwareVersionFailed if the request fails
     * @param minor     will be filled with the returned minor version, or FirmwareVersionFailed if the request fails
     * @return true     true if the request and read completed successfully
     * @return false    false if the request or read fails
     */
    bool getVersion(uint8_t* major, uint8_t* minor);

    /**
     * @brief requests the firmware version from the device
     *
     * @param version   will be filled with the returned firmware version, or FirmwareVersionFailed values if the request fails
     * @return true     true if the request and read completed successfully
     * @return false    false if the request or read fails
     */
    bool getVersion(FirmwareVersion* version);

    /**
     * @brief requests the device to enter DFU mode
     *
     * @return true     true if the request was written successfully
     * @return false    false if the write fails
     */
    bool enterDFU(void);


protected:

    /**
     * @brief performs a request data transaction and fills the provided buffer
     *
     * @param requestDataMessage    request data message to send
     * @param numOfBytesToRequest   number of bytes to request from the device
     * @param buffer                buffer to fill with returned data
     * @param bufferSize            size of buffer
     * @param numOfBytesRead        actual number of bytes read. may differ from numOfBytesToRequest
     * @return true                 true if the request and read completed successfully
     * @return false                false if the request or read fails
     */
    bool requestData(uint8_t  requestDataMessage,
                     size_t   numOfBytesToRequest,
                     uint8_t* buffer,
                     size_t   bufferSize,
                     size_t*  numOfBytesRead);

    /**
     * @brief performs a request operation transaction
     *
     * @param requestOperationMessage   request operation message to send
     * @return true                     true if the request was written successfully
     * @return false                    false if the write fails
     */
    bool requestOperation(uint8_t requestOperationMessage);

    /**
     * @brief performs who am i request to get the device ID of a Qwiic connect module
     *
     * @param deviceID      will be filled with the returned device ID
     * @return true         true if successful
     * @return false        false if it fails at any point
     */
    bool getDeviceID(uint8_t* deviceID);

    /**
     * @brief reads a little-endian float from the provided buffer
     *
     * @note this library assumes IEEE 754 32-bit float values when decoding formatted float data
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

    /**
     * @brief writes data to I2C device at address given in constructor
     *
     * @param buffer        uint8_t array of data to write
     * @param bufferSize    length of data to write
     * @return true         true if write was successful
     * @return false        false if transmission was unsuccessful or written bytes does not equal length
     */
    bool writeBytes(const uint8_t* buffer, size_t bufferSize);

    /**
     * @brief reads requested number of bytes from I2C device at address given in constructor
     *
     * @param numOfBytesToRequest   number of bytes to request to read from I2C device
     * @param buffer                uint8_t array that will be filled with read data. should be at least size of numOfBytesToRequest
     * @param bufferSize            size of buffer
     * @param numOfBytesRead        actual number of bytes read. may differ from numOfBytesToRequest
     *
     * @return true                 true if read completed successfully
     * @return false                false if parameters are invalid, the request fails, a timeout occurs, or the expected number of bytes is not read
     */
    bool readBytes(size_t   numOfBytesToRequest,
                   uint8_t* buffer,
                   size_t   bufferSize,
                   size_t*  numOfBytesRead);


private:

    uint8_t _i2cAddress;
    TwoWire* _wire;
};


#endif /* SENSEKITBOARD_H */
