# Alps Alpine Force Sensor Board Hookup Guide

## Introduction

**Note: A more interactive guide is available here: https://alps-alpine-north-america-inc.github.io/getting_started/force-sensor-module/**

The Alps Alpine Force Sensor Board (Qwiic) reports calibrated applied force in newtons and its underlying amplified differential voltage. It communicates over I2C through the Qwiic Connect System and is supported by the `SenseKitForceSensor` class in the Alps Alpine SenseKit Arduino library. The class also provides zero and span calibration controls.

## Required Materials

- An Alps Alpine Force Sensor Board (Qwiic)
- A Qwiic-compatible microcontroller or an I2C adapter and four-wire I2C connection
- A Qwiic cable
- For span calibration: a steady, known calibration mass or force

## Hardware Hookup

1. Connect the force sensor board to the controller's Qwiic/I2C port.
2. Mount or support the sensing element as required by your mechanical design; apply force steadily and within the component's specified limits.
3. Power the controller.

The default I2C address is `0x74`; `0x75`, `0x76`, and `0x77` are alternate addresses. After a calibration operation, wait for the board to report ready before sending another request.

## Software Setup and Programming

Install this repository as an Arduino library, then open **File > Examples > Alps Alpine SenseKit > ForceSensor**. Select your board and serial port, upload the sketch, and open Serial Monitor at 9600 baud.

The basic example starts by calling `begin()` and `isConnected()`. It prints formatted force in newtons as well as the raw amplifier voltage. The shortened sketch below shows the formatted-reading path.

For the interactive zero and span calibration workflow, open **File > Examples > Alps Alpine SenseKit > ForceSensorCalibration**. This example prompts for a known mass in grams, converts it to newtons, and prints the resulting calibration values.

## Example Code

```cpp
#include <AlpsAlpineSenseKit.h>

SenseKitForceSensor sensor;

void setup() {
  Serial.begin(9600);
  delay(1000);
  sensor.begin();

  if (!sensor.isConnected()) {
    Serial.println("Force Sensor not found.");
    while (true) {}
  }
}

void loop() {
  float forceN;
  if (sensor.getFormattedValues(&forceN)) {
    Serial.print("Force (N): ");
    Serial.println(forceN, 3);
  }
  delay(500);
}
```

This shortened sketch shows the formatted reading path. The linked **ForceSensor** example also prints raw amplifier voltage.

## Calibration

Perform zero calibration with the sensor unloaded and stationary. Wait until `getDataReady()` returns `0x01`, then apply a steady known load and call `performSpanCalibration(knownForceN)`. The recommended span-calibration force is 7 N to 10 N, approximately 714 g to 1020 g. Convert a mass in grams to newtons with:

```cpp
float knownForceN = massGrams * 0.00980665f;
```

Zero calibration clears span calibration. Calibration is not retained through power loss: use `getCalibrationValues()` to save the values externally and `setCalibrationValues()` to restore them after power-up.

## Functions

| Function | Description |
| --- | --- |
| `getFormattedValues(&forceN)` | Reads calibrated force in newtons. |
| `getRawValues(&voltageV)` | Reads the zero-offset-adjusted amplifier voltage. |
| `performZeroCalibration()` | Establishes the unloaded baseline and clears span calibration. |
| `performSpanCalibration(knownForceN)` | Establishes the force scale using a known positive force. |
| `getCalibrationValues(&values)` | Reads slope, offset, zero reference, and span-calibration validity. |
| `setCalibrationValues(values)` | Applies previously saved finite calibration values. |

Check every read or operation return value. After zero, span, or set-calibration operations, wait for `getDataReady()` to return `0x01` before making another request.

## Troubleshooting

- If the sensor is not found, verify the cable, I2C wiring, power, and address (`0x74` by default).
- If the unloaded reading is nonzero, repeat zero calibration with all load removed and the sensor stationary.
- If the calibrated force is inaccurate, repeat zero calibration before span calibration and use a known, steady force.
- If calibration disappears after restart, save `CalibrationValues` in your application and restore them with `setCalibrationValues()`.

## Resources and Going Further

- [Library header](../src/SenseKitForceSensor.h)
- [Basic reading example](../examples/ForceSensor/ForceSensor.ino)
- [Calibration example](../examples/ForceSensorCalibration/ForceSensorCalibration.ino)
- [Alps Alpine SenseKit README](../README.md)
