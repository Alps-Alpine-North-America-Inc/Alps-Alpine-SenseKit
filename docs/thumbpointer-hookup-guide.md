# Alps Alpine ThumbPointer HMI Board Hookup Guide

## Introduction

**Note: A more interactive guide is available here: https://alps-alpine-north-america-inc.github.io/getting_started/thumbpointer-module/**

The Alps Alpine ThumbPointer HMI Board (Qwiic) is a two-axis thumb control with an integrated push switch. It communicates over I2C through the Qwiic Connect System and is supported by the `SenseKitThumbPointer` class in the Alps Alpine SenseKit Arduino library. The class returns normalized X/Y position, switch state, raw 12-bit analog readings, and provides a center-calibration operation.

## Required Materials

- An Alps Alpine ThumbPointer HMI Board (Qwiic)
- A Qwiic-compatible microcontroller or an I2C adapter and four-wire I2C connection
- A Qwiic cable

## Hardware Hookup

1. Connect the ThumbPointer board to the controller's Qwiic/I2C port.
2. Secure the ThumbPointer in its intended mechanical orientation.
3. Power the controller.

The default I2C address is `0x62`; alternate addresses are `0x63`, `0x64`, and `0x65`.

## Software Setup and Programming

Install this repository as an Arduino library, then open **File > Examples > Alps Alpine SenseKit > ThumbPointer**. Select your board and serial port, upload the sketch, and open Serial Monitor at 9600 baud.

The basic example starts by calling `begin()` and `isConnected()`. It prints formatted X/Y position and switch state as well as the raw 12-bit X/Y readings and active-low raw switch state. The shortened sketch below shows the formatted-reading path.

If the neutral mechanical center needs to be set at startup, open **File > Examples > Alps Alpine SenseKit > ThumbPointerCalibration**. This example requests center calibration, waits for the board to report ready, then prints calibrated formatted X/Y positions.

## Example Code

```cpp
#include <AlpsAlpineSenseKit.h>

SenseKitThumbPointer thumbPointer;

void setup() {
  Serial.begin(9600);
  delay(1000);
  thumbPointer.begin();

  if (!thumbPointer.isConnected()) {
    Serial.println("ThumbPointer not found.");
    while (true) {}
  }
}

void loop() {
  SenseKitThumbPointer::FormattedValues values;
  if (thumbPointer.getFormattedValues(&values)) {
    Serial.print("X, Y: ");
    Serial.print(values.formattedXAxis, 3);
    Serial.print(", ");
    Serial.print(values.formattedYAxis, 3);
    Serial.print("; pressed: ");
    Serial.println(values.switchPressed == thumbPointer.SwitchPressed ? "yes" : "no");
  }
  delay(500);
}
```

## Data Formats and Functions

| Function | Description |
| --- | --- |
| `getFormattedValues(&values)` | Reads normalized X/Y values from -1 to 1 and active-high switch state. |
| `getRawValues(&values)` | Reads raw X/Y values from 0 to 4095 and the active-low raw switch state. |
| `performBuiltInCalibration()` | Sets the current mechanical center as the formatted-position zero. |
| `getFormattedXPosition()` / `getFormattedYPosition()` | Read a formatted axis directly. |
| `getRawXPosition()` / `getRawYPosition()` | Read a raw axis directly. |

For formatted data, `0` is center and the switch uses `SwitchPressed` (`1`) when pressed. The raw switch is active-low: `0` means pressed and `1` means not pressed. Always check the Boolean return value of the `get...Values()` functions before using their output.

## Center Calibration

Leave the control untouched at its mechanical center, call `performBuiltInCalibration()`, then wait for `getDataReady()` to return `0x01` before requesting readings. Center calibration is cleared at power-up, so repeat it whenever the system starts if your application requires it.

## Troubleshooting

- If the board is not found, verify the Qwiic/I2C connection, power, and selected address.
- If the center reading is offset, run center calibration with the control mechanically centered and untouched.
- If the press state appears inverted, distinguish the active-high formatted switch from the active-low raw switch.

## Resources and Going Further

- [Library header](../src/SenseKitThumbPointer.h)
- [Reading example](../examples/ThumbPointer/ThumbPointer.ino)
- [Calibration example](../examples/ThumbPointerCalibration/ThumbPointerCalibration.ino)
- [Alps Alpine SenseKit README](../README.md)
