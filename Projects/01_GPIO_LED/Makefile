
# Project
TARGET = gpio_led    
BUILD_DIR = build

# Toolchain
CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

# MCU configuration
CPU = -mcpu=cortex-m33 -mthumb -mfloat-abi=soft

# Directories
DEVICE_DIR = ../../Drivers/cmsis-device-h5/Include
CMSIS_DIR  = ../../Drivers/CMSIS_6/CMSIS/Core/Include

# Include paths
INCLUDES = -ICore \
           -I$(DEVICE_DIR) \
           -I$(CMSIS_DIR)

# Compiler flags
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

# Linker script
LDSCRIPT = linker/STM32H533xx_FLASH.ld

LDFLAGS = $(CPU) \
          -T$(LDSCRIPT) \
          -Wl,--gc-sections \
          -Wl,-Map=$(BUILD_DIR)/$(TARGET).map \
          --specs=nano.specs \
          --specs=nosys.specs \
          -nostartfiles

# Source files
C_SOURCES = Core/main.c \
            Core/system_stm32h5xx.c \
			Core/runtime.c

ASM_SOURCES = startup/startup_stm32h533xx.s

OBJECTS = $(patsubst %.c,$(BUILD_DIR)/%.o,$(C_SOURCES)) \
          $(patsubst %.s,$(BUILD_DIR)/%.o,$(ASM_SOURCES))

# Default target
all: $(BUILD_DIR)/$(TARGET).elf \
     $(BUILD_DIR)/$(TARGET).bin

# Compile C files
$(BUILD_DIR)/%.o: %.c
	@if not exist "$(dir $@)" mkdir "$(dir $@)"
	$(CC) $(CFLAGS) -c $< -o $@

# Assemble startup file
$(BUILD_DIR)/%.o: %.s
	@if not exist "$(dir $@)" mkdir "$(dir $@)"
	$(CC) $(CPU) -x assembler-with-cpp $(INCLUDES) \
	    -DSTM32H533xx -c $< -o $@

# Link
$(BUILD_DIR)/$(TARGET).elf: $(OBJECTS)
	$(CC) $(OBJECTS) $(LDFLAGS) -o $@
	$(SIZE) $@

# Generate binary
$(BUILD_DIR)/$(TARGET).bin: $(BUILD_DIR)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

# Clean
clean:
	@if exist "$(BUILD_DIR)" rmdir /s /q "$(BUILD_DIR)"

.PHONY: all clean
