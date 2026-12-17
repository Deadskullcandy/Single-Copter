
# ==========================================
# SINGLE COPTER - AVR FIRMWARE
# Target: Arduino Uno (ATmega328P)
# ==========================================

.DEFAULT_GOAL := all

# ------------------------------------------
# 1. PROJECT CONFIGURATION
# ------------------------------------------

PROJECT = single_copter
MCU = atmega328p
F_CPU = 16000000UL

CC = avr-gcc
OBJCOPY = avr-objcopy
AVRDUDE = avrdude

BUILD = build


# ------------------------------------------
# 2. COMPILER SETTINGS
# ------------------------------------------

CFLAGS = -mmcu=$(MCU) \
         -DF_CPU=$(F_CPU) \
         -Os \
         -std=gnu11 \
         -Wall \
         -Wextra \
         -MMD \
         -MP \
         -Iinclude

LDFLAGS = -mmcu=$(MCU)


# ------------------------------------------
# 3. SOURCE FILES
# ------------------------------------------

# Add modules here as you implement them.
COMMON_SRC = \
    src/spi.c \
    src/i2c.c \
    src/mpu6500.c \
    src/bmi160.c \
    src/pca9685.c

# Main firmware
FIRMWARE_SRC = src/main.c $(COMMON_SRC)

# Independent hardware tests
SPI_TEST_SRC = tests/test_spi.c src/spi.c
I2C_TEST_SRC = tests/test_i2c.c src/i2c.c

# Object file paths
FIRMWARE_OBJ = $(patsubst %.c,$(BUILD)/%.o,$(FIRMWARE_SRC))
SPI_TEST_OBJ = $(patsubst %.c,$(BUILD)/%.o,$(SPI_TEST_SRC))
I2C_TEST_OBJ = $(patsubst %.c,$(BUILD)/%.o,$(I2C_TEST_SRC))


# ------------------------------------------
# 4. DEFAULT BUILD
# ------------------------------------------

all: firmware


# ------------------------------------------
# 5. COMPILE C SOURCE FILES
# ------------------------------------------

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@


# ------------------------------------------
# 6. MAIN FIRMWARE
# ------------------------------------------

firmware: $(BUILD)/$(PROJECT).hex

$(BUILD)/$(PROJECT).elf: $(FIRMWARE_OBJ)
	$(CC) $(LDFLAGS) $^ -o $@

$(BUILD)/$(PROJECT).hex: $(BUILD)/$(PROJECT).elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@


# ------------------------------------------
# 7. SPI TEST FIRMWARE
# ------------------------------------------

test-spi: $(BUILD)/test_spi.hex

$(BUILD)/test_spi.elf: $(SPI_TEST_OBJ)
	$(CC) $(LDFLAGS) $^ -o $@

$(BUILD)/test_spi.hex: $(BUILD)/test_spi.elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@


# ------------------------------------------
# 8. I2C TEST FIRMWARE
# ------------------------------------------

test-i2c: $(BUILD)/test_i2c.hex

$(BUILD)/test_i2c.elf: $(I2C_TEST_OBJ)
	$(CC) $(LDFLAGS) $^ -o $@

$(BUILD)/test_i2c.hex: $(BUILD)/test_i2c.elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@


# ------------------------------------------
# 9. UPLOAD CONFIGURATION
# ------------------------------------------

PORT ?= /dev/cu.usbmodem101
PROGRAMMER = arduino
BAUD = 115200

upload: firmware
	$(AVRDUDE) -p m328p -c $(PROGRAMMER) \
	    -P $(PORT) -b $(BAUD) \
	    -U flash:w:$(BUILD)/$(PROJECT).hex:i

upload-test-spi: test-spi
	$(AVRDUDE) -p m328p -c $(PROGRAMMER) \
	    -P $(PORT) -b $(BAUD) \
	    -U flash:w:$(BUILD)/test_spi.hex:i

upload-test-i2c: test-i2c
	$(AVRDUDE) -p m328p -c $(PROGRAMMER) \
	    -P $(PORT) -b $(BAUD) \
	    -U flash:w:$(BUILD)/test_i2c.hex:i


# ------------------------------------------
# 10. CLEAN BUILD FILES
# ------------------------------------------

clean:
	rm -rf $(BUILD)


# ------------------------------------------
# 11. HEADER DEPENDENCIES
# ------------------------------------------

-include $(FIRMWARE_OBJ:.o=.d)
-include $(SPI_TEST_OBJ:.o=.d)
-include $(I2C_TEST_OBJ:.o=.d)


# ------------------------------------------
# 12. PHONY TARGETS
# ------------------------------------------

.PHONY: all firmware test-spi test-i2c \
        upload upload-test-spi upload-test-i2c clean
