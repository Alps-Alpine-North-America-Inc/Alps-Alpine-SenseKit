# Alps Alpine Resistive Position Sensor Board Hookup Guide

## Introduction

**Note: A more interactive guide is available here: https://alps-alpine-north-america-inc.github.io/getting_started/resistive-position-sensor-module/**

The Alps Alpine Resistive Position Sensor Board (Qwiic) reports angular position. It communicates over I2C through the Qwiic Connect System and is supported by the `SenseKitResistivePositionSensor` class in the Alps Alpine SenseKit Arduino library. The class supports both board populations: RDC9 reports 0–260 degrees and RD6 reports 0–320 degrees.

## Required Materials

- An Alps Alpine Resistive Position Sensor Board (Qwiic), RDC9 or RD6
- A Qwiic-compatible microcontroller or an I2C adapter and four-wire I2C connection
- A Qwiic cable

## Hardware Hookup

1. Connect the sensor board to the controller's Qwiic/I2C port.
2. Connect the sensor's mechanical actuator to the mechanism being measured without exceeding its specified travel.
3. Power the controller.

Choose the library board population that matches the hardware. RDC9 uses `0x5C` by default and may use `0x5D`–`0x5F`; RD6 uses `0x58` by default and may use `0x59`–`0x5B`.

## Software Setup and Programming

Install this repository as an Arduino library, then open **File > Examples > Alps Alpine SenseKit > ResistivePositionSensorRDC9** or **ResistivePositionSensorRD6**, matching the fitted board population. Select your board and serial port, upload the sketch, and open Serial Monitor at 9600 baud.

Both examples start by calling `begin()` and `isConnected()`. They print the formatted angle and raw 12-bit position reading, then show the raw-to-angle conversion for their fitted board population. RDC9 demonstrates the 0–260 degree range; RD6 demonstrates the 0–320 degree range. The shortened sketch below shows the formatted-reading path for RDC9.

## Example Code

```cpp
#include <AlpsAlpineSenseKit.h>

SenseKitResistivePositionSensor sensor(
  SenseKitResistivePositionSensor::RDC9);

void setup() {
  Serial.begin(9600);
  delay(1000);
  sensor.begin();

  if (!sensor.isConnected()) {
    Serial.println("Resistive Position Sensor not found.");
    while (true) {}
  }
}

void loop() {
  uint16_t angleDegrees;
  if (sensor.getFormattedValues(&angleDegrees)) {
    Serial.print("Angle (degrees): ");
    Serial.println(angleDegrees);
  }
  delay(500);
}
```

For RD6, construct the class with `SenseKitResistivePositionSensor::RD6` instead. To use a non-default address, supply the board population and address:

```cpp
SenseKitResistivePositionSensor sensor(
  SenseKitResistivePositionSensor::RD6,
  Wire,
  SenseKitResistivePositionSensor::RD6AlternateI2CAddress1);
```

## Data Formats and Functions

| Function | Description |
| --- | --- |
| `getFormattedValues(&angleDegrees)` | Reads the board-calculated angle in whole degrees. |
| `getRawValues(&position)` | Reads the 12-bit raw position value, 0–4095. |
| `getAngle()` | Returns the formatted angle directly. |
| `getRawPosition()` | Returns the raw position directly. |
| `getVariant()` | Returns the variant configured in the constructor. |

The raw reading can be converted to an approximate angle:

```cpp
float angleA = rawPosition / 4095.0f * 260.0f;
float angleB = rawPosition / 4095.0f * 320.0f;
```

Check the Boolean result of `getFormattedValues()` and `getRawValues()` before using their output. Readings outside the component's normal mechanical travel can be unexpected.

## Troubleshooting

- If `isConnected()` fails, check the cable, I2C wiring, power, selected variant, and address.
- If the angle range is wrong, confirm that the sketch's `RDC9` or `RD6` value matches the board population.
- If readings are erratic, inspect the mechanical coupling and keep the actuator within its specified travel.

## Resources and Going Further

- [Library header](../src/SenseKitResistivePositionSensor.h)
- [RDC9 example](../examples/ResistivePositionSensorRDC9/ResistivePositionSensorRDC9.ino)
- [RD6 example](../examples/ResistivePositionSensorRD6/ResistivePositionSensorRD6.ino)
- [Alps Alpine SenseKit README](../README.md)
