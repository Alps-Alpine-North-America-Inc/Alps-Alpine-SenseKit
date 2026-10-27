# Alps Alpine Dual Switching Magnetic Sensor Board Hookup Guide

## Introduction

**Note: A more interactive guide is available here: https://alps-alpine-north-america-inc.github.io/getting_started/dual-magnetic-module/**

The Alps Alpine Dual Switching Magnetic Sensor Board (Qwiic) reports whether a north pole, south pole, or no pole is detected. It communicates over I2C through the Qwiic Connect System and is supported by the `SenseKitDualSwitchingMagneticSensor` class in the Alps Alpine SenseKit Arduino library.

## Required Materials

- An Alps Alpine Dual Switching Magnetic Sensor Board (Qwiic)
- A Qwiic-compatible microcontroller or an I2C adapter and four-wire I2C connection
- A Qwiic cable
- A magnet with identifiable north and south poles

## Hardware Hookup

1. Disconnect power from the controller.
2. Connect the sensor board to the controller's Qwiic/I2C port with a Qwiic cable.
3. Power the controller. The Qwiic connection carries power, ground, SDA, and SCL.
4. Bring a magnet near the sensor and test each pole separately.

The default I2C address is `0x20`. Address options are `0x20` through `0x23`; select the matching constructor address when using an alternate board address.

## Software Setup and Programming

Install this repository as an Arduino library, then open **File > Examples > Alps Alpine SenseKit > DualSwitchingMagneticSensor**. Select your board and serial port, upload the sketch, and open Serial Monitor at 9600 baud.

The linked example starts by calling `begin()` and `isConnected()`. It prints formatted pole detection as well as the two raw switch states; the shortened sketch below shows the formatted-reading path.

## Example Code

```cpp
#include <AlpsAlpineSenseKit.h>

SenseKitDualSwitchingMagneticSensor sensor;

void setup() {
  Serial.begin(9600);
  delay(1000);
  sensor.begin();

  if (!sensor.isConnected()) {
    Serial.println("Dual Switching Magnetic Sensor not found.");
    while (true) {}
  }
}

void loop() {
  SenseKitDualSwitchingMagneticSensor::DetectedMagneticPole pole;
  if (sensor.getFormattedValues(&pole)) {
    if (pole == SenseKitDualSwitchingMagneticSensor::SouthPoleDetected) {
      Serial.println("South pole detected");
    } else if (pole == SenseKitDualSwitchingMagneticSensor::NorthPoleDetected) {
      Serial.println("North pole detected");
    } else {
      Serial.println("No pole detected");
    }
  }
  delay(500);
}
```

## Functions

| Function | Description |
| --- | --- |
| `begin()` | Initializes the selected I2C bus. |
| `isConnected()` | Confirms that the expected sensor board responds. |
| `getFormattedValues(&pole)` | Reads `NoPoleDetected`, `SouthPoleDetected`, or `NorthPoleDetected`. |
| `getRawValues(&values)` | Reads the individual south and north switch outputs. |
| `getDetectedMagneticPole()` | Returns the formatted pole value directly. |

Raw switch outputs are active-low: `SwitchDetected` (`0`) means that switch detects its corresponding pole; `SwitchNotDetected` (`1`) means it does not. Always check the `bool` result of `getFormattedValues()` or `getRawValues()` before using the output.

To select a non-default address or I2C bus, pass them to the constructor:

```cpp
SenseKitDualSwitchingMagneticSensor sensor(
  Wire1, SenseKitDualSwitchingMagneticSensor::AlternateI2CAddress1);
```

## Troubleshooting

- If `isConnected()` fails, check the Qwiic cable orientation, power, SDA, and SCL connections, then verify the selected I2C address.
- If a pole is not detected, move the magnet closer and test the opposite magnet face. Magnetic-field strength and orientation affect the result.
- If raw switch states look reversed, remember they are active-low.

## Resources and Going Further

- [Library header](../src/SenseKitDualSwitchingMagneticSensor.h)
- [Complete example](../examples/DualSwitchingMagneticSensor/DualSwitchingMagneticSensor.ino)
- [Alps Alpine SenseKit README](../README.md)
