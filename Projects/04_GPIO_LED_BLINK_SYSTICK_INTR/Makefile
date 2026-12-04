
# ==================================================
# Project Configuration
# ==================================================

TARGET   = gpio_led_blink_systick_interrupt
BUILD_DIR = build

ELF_FILE = $(BUILD_DIR)/$(TARGET).elf
BIN_FILE = $(BUILD_DIR)/$(TARGET).bin
MAP_FILE = $(BUILD_DIR)/$(TARGET).map


# ==================================================
# ARM GCC Toolchain
# ==================================================

CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size


# ==================================================
# MCU Configuration
# ==================================================

CPU = -mcpu=cortex-m33 -mthumb -mfloat-abi=soft


# ==================================================
# Include Directories
# ==================================================

DEVICE_DIR = ../../Drivers/cmsis-device-h5/Include
CMSIS_DIR  = ../../Drivers/CMSIS_6/CMSIS/Core/Include

INCLUDES = -ICore \
           -I$(DEVICE_DIR) \
           -I$(CMSIS_DIR)


# ==================================================
# Compiler Flags
# ==================================================

CFLAGS = $(CPU) \
         -std=c11 \
         -O0 \
         -g3 \
         -Wall \
         -Wextra \
         -ffunction-sections \
         -fdata-sections \
         -DSTM32H533xx \
         $(INCLUDES)


# ==================================================
# Linker Configuration
# ==================================================

LDSCRIPT = linker/STM32H533xx_FLASH.ld

LDFLAGS = $(CPU) \
          -T$(LDSCRIPT) \
          -Wl,--gc-sections \
          --specs=nano.specs \
          --specs=nosys.specs \
          -nostartfiles


# ==================================================
# Source Files
# ==================================================

C_SOURCES = Core/main.c \
            Core/system_stm32h5xx.c \
            Core/runtime.c

ASM_SOURCES = startup/startup_stm32h533xx.s


# ==================================================
# Object Files
# ==================================================

OBJECTS = $(patsubst %.c,$(BUILD_DIR)/%.o,$(C_SOURCES)) \
          $(patsubst %.s,$(BUILD_DIR)/%.o,$(ASM_SOURCES))


# ==================================================
# Default Build Target
# ==================================================

.PHONY: all clean

all: $(ELF_FILE) $(BIN_FILE)


# ==================================================
# Compile C Source Files
# ==================================================

$(BUILD_DIR)/%.o: %.c
	@if not exist "$(dir $@)" mkdir "$(dir $@)"
	$(CC) $(CFLAGS) -c $< -o $@


# ==================================================
# Assemble Startup File
# ==================================================

$(BUILD_DIR)/%.o: %.s
	@if not exist "$(dir $@)" mkdir "$(dir $@)"
	$(CC) $(CPU) -x assembler-with-cpp $(INCLUDES) \
	    -DSTM32H533xx -c $< -o $@


# ==================================================
# Link Object Files
# ==================================================

$(ELF_FILE): $(OBJECTS) $(LDSCRIPT)
	$(CC) $(OBJECTS) $(LDFLAGS) -Wl,-Map=$(MAP_FILE) -o $@
	$(SIZE) $@


# ==================================================
# Generate BIN File
# ==================================================

$(BIN_FILE): $(ELF_FILE)
	$(OBJCOPY) -O binary $< $@


# ==================================================
# Clean Build Files
# ==================================================

clean:
	@if exist "$(BUILD_DIR)" rmdir /s /q "$(BUILD_DIR)"
