# Alps Alpine SenseKit

Arduino library for Alps Alpine Qwiic Connect sensor and HMI boards. It provides a small, typed API for reading board-formatted values and the raw component readings over I2C.

Supported boards:

- Alps Alpine Dual Switching Magnetic Sensor Board (Qwiic)
- Alps Alpine Force Sensor Board (Qwiic)
- Alps Alpine Resistive Position Sensor Board (Qwiic), RDC9 and RD6
- Alps Alpine ThumbPointer HMI Board (Qwiic)

More information is available here: https://alps-alpine-north-america-inc.github.io

## Getting started guides

| Board | Guide |
| --- | --- |
| Dual Switching Magnetic Sensor | [Getting started](https://alps-alpine-north-america-inc.github.io/getting_started/dual-magnetic-module/) |
| Force Sensor | [Getting started](https://alps-alpine-north-america-inc.github.io/getting_started/force-sensor-module/) |
| Resistive Position Sensor | [Getting started](https://alps-alpine-north-america-inc.github.io/getting_started/resistive-position-sensor-module/) |
| ThumbPointer HMI | [Getting started](https://alps-alpine-north-america-inc.github.io/getting_started/thumbpointer-module/) |

## Installation

Install this repository as an Arduino library, then include the umbrella header in a sketch:

```cpp
#include <AlpsAlpineSenseKit.h>
```

Connect the board to the I2C bus. Qwiic boards use the standard `Wire` bus by default. Each sensor constructor also accepts a `TwoWire` instance when a different I2C bus is required.

## Basic use

Create the class for the connected board, call `begin()`, and confirm the expected board is connected before reading values.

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
    Serial.println(forceN);
  }
  delay(500);
}
```

The `getFormattedValues()` and `getRawValues()` methods return `true` only when the I2C request and response succeed. Check their return value before using the output parameter.

## Boards and I2C addresses

Each board supports four addresses selected by its A0 and A1 address pins.

| Board | Default address | Alternate addresses |
| --- | ---: | --- |
| Dual Switching Magnetic Sensor | `0x20` | `0x21`, `0x22`, `0x23` |
| Force Sensor | `0x74` | `0x75`, `0x76`, `0x77` |
| Resistive Position Sensor RDC9 | `0x5C` | `0x5D`, `0x5E`, `0x5F` |
| Resistive Position Sensor RD6 | `0x58` | `0x59`, `0x5A`, `0x5B` |
| ThumbPointer HMI | `0x62` | `0x63`, `0x64`, `0x65` |

Pass the I2C bus first and the desired address enum second when the board is not using its default address. For example:

```cpp
SenseKitForceSensor sensor(Wire, SenseKitForceSensor::AlternateI2CAddress1);
```

## Sensor APIs and data formats

### Dual Switching Magnetic Sensor

Use `SenseKitDualSwitchingMagneticSensor`.

- `getFormattedValues()` returns one of `NoPoleDetected`, `SouthPoleDetected`, or `NorthPoleDetected`.
- `getRawValues()` returns the South and North switch outputs. Both switches are active-low: `0` means the relevant pole is detected and `1` means it is not detected.

### Force Sensor

Use `SenseKitForceSensor`.

- `getFormattedValues()` returns force in newtons as a `float`.
- `getRawValues()` returns the amplified differential analog reading as a `float` in volts, with the current zero-calibration offset already applied.
- `performZeroCalibration()` establishes an unloaded baseline and clears span calibration. `performSpanCalibration(knownForceN)` establishes the force scale using a known, steady force in newtons. Wait for `getDataReady()` after either operation.
- `getCalibrationValues()` reads the slope, intercept, zero reference, and span-calibration validity flag. `setCalibrationValues()` reapplies externally saved values after power-up; calibration values are not stored in flash.
- For a known calibration mass, convert grams to the force required by `performSpanCalibration()` with `newtons = grams * 0.00980665`. The application note recommends a calibration load of about 714 g to 1020 g (7 N to 10 N). See `ForceSensorCalibration` for an interactive workflow.

### Resistive Position Sensor

Use `SenseKitResistivePositionSensor` and specify its population variant. The constructor selects the correct default I2C address for that variant.

```cpp
SenseKitResistivePositionSensor rdc9(SenseKitResistivePositionSensor::RDC9);
SenseKitResistivePositionSensor rd6(SenseKitResistivePositionSensor::RD6);
```

- `getFormattedValues()` returns the angle in degrees: RDC9 supports `0` to `260` degrees; RD6 supports `0` to `320` degrees.
- `getRawValues()` returns the 12-bit analog position reading from `0` to `4095`.
- To calculate an angle from raw data, use `raw / 4095.0 * 260.0` for RDC9, or `raw / 4095.0 * 320.0` for RD6. Values outside the component's normal travel may be unexpected.

### ThumbPointer HMI

Use `SenseKitThumbPointer`.

- `getFormattedValues()` returns normalized X and Y values from `-1` to `1`, with the center at `0`, plus an active-high pressed state (`1` pressed, `0` not pressed).
- `getRawValues()` returns raw X and Y analog readings from `0` to `4095`, plus the active-low raw switch value (`0` pressed, `1` not pressed).
- `performBuiltInCalibration()` sets the current centered ThumbPointer position as the zero offset. Keep the control mechanically centered while requesting calibration, then wait for `getDataReady()` to report ready before requesting more data. Calibration resets at power-up.

## Examples

The following ready-to-upload examples are included. They use `Serial` at 9600 baud and wait one second after startup so setup messages are visible.

| Example | Description |
| --- | --- |
| [DualSwitchingMagneticSensor](examples/DualSwitchingMagneticSensor/DualSwitchingMagneticSensor.ino) | Formatted pole detection and raw active-low switches |
| [ForceSensor](examples/ForceSensor/ForceSensor.ino) | Force in newtons and raw amplifier reading |
| [ForceSensorCalibration](examples/ForceSensorCalibration/ForceSensorCalibration.ino) | Interactive zero and span calibration using a mass entered in grams |
| [ResistivePositionSensorRDC9](examples/ResistivePositionSensorRDC9/ResistivePositionSensorRDC9.ino) | RDC9 angle and raw-position conversion |
| [ResistivePositionSensorRD6](examples/ResistivePositionSensorRD6/ResistivePositionSensorRD6.ino) | RD6 angle and raw-position conversion |
| [ThumbPointer](examples/ThumbPointer/ThumbPointer.ino) | Formatted positions, switch state, and raw pin readings |
| [ThumbPointerCalibration](examples/ThumbPointerCalibration/ThumbPointerCalibration.ino) | Center calibration and formatted positions |

## Local hookup guides

These standalone guides follow the familiar Qwiic hookup-guide flow: materials, hardware setup, software, example code, troubleshooting, and further resources.

| Board | Guide |
| --- | --- |
| Dual Switching Magnetic Sensor | [Hookup guide](docs/dual-switching-magnetic-sensor-hookup-guide.md) |
| Force Sensor | [Hookup guide](docs/force-sensor-hookup-guide.md) |
| Resistive Position Sensor | [Hookup guide](docs/resistive-position-sensor-hookup-guide.md) |
| ThumbPointer HMI | [Hookup guide](docs/thumbpointer-hookup-guide.md) |

## Base-board methods

All sensor classes inherit from `SenseKitBoard`, which provides:

- `begin()` to initialize the selected I2C bus
- `getDataReady()` to check whether the board is ready after power-up or an operation
- `getVersion()` to read firmware major and minor versions
- `enterDFU()` to request DFU mode

`getFormattedData()` and `getRawData()` are low-level buffer APIs. Prefer the board-specific `getFormattedValues()` and `getRawValues()` methods, which decode the returned bytes into useful types.

## License

This library is distributed under the Alps Alpine license included in the source-file headers. Review those terms before redistribution or use.
