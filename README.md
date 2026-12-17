# Single Copter

An experimental single-rotor flight controller written in bare-metal C for the ATmega328P (Arduino Uno). The project explores register-level programming, sensor communication, orientation estimation and closed-loop flight control.

## Current status

Early firmware development. The SPI driver, BMI160 initialization and software delay routines are in progress. The current firmware does not yet build successfully or implement flight control. See the [development log](docs/PROGRESS.md) for known issues and milestones.

## Hardware and tools

- Arduino Uno / ATmega328P at 16 MHz
- Bosch BMI160 accelerometer and gyroscope over four-wire SPI
- AVR-GCC, AVR Binutils, GNU Make and AVRDUDE
- Planned: MPU-6500, PCA9685 servo controller and I2C support

## Repository layout

| Path | Purpose |
| --- | --- |
| `src/main.c` | Firmware entry point |
| `src/spi.c` | AVR SPI master driver |
| `src/bmi160.c` | BMI160 initialization and register access |
| `src/timer.c` | Software delay routines |
| `include/` | MCU register definitions and driver headers |
| `docs/` | Development notes and design decisions |
| `Makefile` | Build and upload targets |

## Build and upload

After the remaining build issues are resolved, run:

```sh
make
```

For an Arduino Uno connected over USB, specify its serial port:

```sh
make upload PORT=/dev/cu.usbmodem101
```

Replace the example port with the actual device name. Hardware tests will be added as the individual drivers are completed.

## Documentation

- [Development progress and roadmap](docs/PROGRESS.md)
- [ATmega328P datasheet](https://docs.arduino.cc/resources/datasheets/ATmega328P-datasheet.pdf)
- [BMI160 datasheet](https://www.bosch-sensortec.com/media/boschsensortec/downloads/datasheets/bst-bmi160-ds000.pdf)
