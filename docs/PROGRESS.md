# Development log

## December 17, 2026 — SPI and BMI160 driver bring-up

**Stage:** Early firmware development and sensor integration.

### Work in progress

- Initial ATmega328P project structure and AVR Makefile.
- Register-level SPI master initialization and byte transfers.
- BMI160 chip identification, power-mode setup and register configuration.
- Custom cycle-based delays implemented using AVR assembly.
- Initial read/write helpers for the BMI160.

### Target BMI160 configuration

| Parameter | Target |
| --- | --- |
| SPI mode | Mode 0 |
| SPI clock | 250 kHz at 16 MHz CPU clock |
| Accelerometer sample rate | 200 Hz |
| Accelerometer range | ±8 g |
| Gyroscope sample rate | 200 Hz |
| Gyroscope range | ±1000 degrees/s |

The settings are targets from the current source code. Successful configuration and sensor readback have yet to be verified.

### SPI logical pin mapping

| Signal | ATmega328P | Arduino Uno |
| --- | --- | --- |
| CSB | PB2 | D10 |
| MOSI | PB3 | D11 |
| MISO | PB4 | D12 |
| SCK | PB5 | D13 |

CSB is active low. Confirm voltage compatibility with the particular breakout board before wiring.

### Known issues from code review

- [ ] Correct the AVR register definitions to use data-memory addresses.
- [ ] Correct the CSB transaction polarity and keep CSB high when idle.
- [ ] Resolve conflicting SPI function names and declare public functions in headers.
- [ ] Implement BMI160 register reads using the read bit and a second byte transfer.
- [ ] Correct the BMI160 read/write helpers and release CSB on failure.
- [ ] Fix delay function linkage, assembly syntax and optimization behavior.
- [ ] Update the Makefile to reference available source files.
- [ ] Call the initialization routine from the firmware entry point.
- [ ] Implement the BMI160 burst read for accelerometer and gyroscope samples.

### Validation milestones

- [ ] Compile and link the firmware.
- [ ] Verify the BMI160 chip ID (0xD1) over SPI.
- [ ] Verify accelerometer and gyroscope normal power modes and configuration readback.
- [ ] Capture and compare stationary raw IMU data.
- [ ] Calibrate sensor offsets and validate sample timing and units.

### Planned development

1. Implement I2C and the remaining peripheral drivers.
2. Add orientation estimation and compare candidate filters under the ATmega328P resource constraints.
3. Implement and bench-test actuator command generation.
4. Develop the flight control loop and validate it on a restrained test rig before attempting flight.

### Review record

A Makefile dry run and compiler checks identified the build blockers listed above. The current firmware has not been validated on the target hardware.
