# This file is to generate the firmware file to be uploaded to the board using 
# the make command in both windows and linux environments
# for more information about the required tools and setup, please refer to the readme file
# CopyRight: 2023 (c) SFU Robot Soccer Club - Bandits FC

# Directories
DEVICEDIR		= device
INTERFACEDIR	= device/interface
TARGETDIR		= device/target
DRIVERSDIR		= drivers
SRCDIR			= src
INCDIR			= inc
BUILDDIR		= build
MKDIR			= mkdir

# Debugger Configurations
DBGCFG=freedap.cfg # motherboard
# DBGCFG=dev.cfg	   # dev board

# Tools
PREFIX		= arm-none-eabi
#PREFIX = /Applications/ArmGNUToolchain/14.2.rel1/arm-none-eabi/bin/arm-none-eabi

CC			= $(PREFIX)-gcc
OBJCOPY		= $(PREFIX)-objcopy
OBJDUMP		= $(PREFIX)-objdump
SIZE		= $(PREFIX)-size

# Various Source Files
DRIVERS		= $(notdir $(wildcard $(DRIVERSDIR)/*))
SRCS		= $(patsubst %.c,%,$(notdir $(filter-out $(SRCDIR)/main.c, $(wildcard $(SRCDIR)/*))))

# Inlcude directories
INCLUDES	+= -I $(DEVICEDIR)
INCLUDES	+= -I $(INCDIR)
INCLUDES	+= $(addprefix -I $(DRIVERSDIR)/,$(notdir $(wildcard $(DRIVERSDIR)/*)))
# Add system headers path
INCLUDES += -I /Applications/ArmGNUToolchain/14.2.rel1/arm-none-eabi/include
INCLUDES += -I /Applications/ArmGNUToolchain/14.2.rel1/arm-none-eabi/include/sys
INCLUDES += -I /Applications/ArmGNUToolchain/14.2.rel1/arm-none-eabi/lib/gcc/arm-none-eabi/14.2.1/include
# Defines
DEFINES		+= -D DONT_USE_CMSIS_INIT
DEFINES		+= -D F_CPU=300000000
DEFINES		+= -D F_PCLK=150000000

# This flag has to be set for debugging and stepping through the code as if interrupt handlers are enabled
# they will stop stepping through the code. All irq_handler functions have to be wrapped with this flag
ifdef NO_IRQ
DEFINES		+= -D NO_IRQ
DEFINES		+= -D TEST_LOGGING
endif
# ARM GCC include paths
ARM_GCC_PATH=/opt/homebrew/Cellar/arm-none-eabi-gcc/14.2.0
INCLUDES += -I $(ARM_GCC_PATH)/arm-none-eabi/include
INCLUDES += -I $(ARM_GCC_PATH)/arm-none-eabi/include/sys
INCLUDES += -I $(ARM_GCC_PATH)/lib/gcc/arm-none-eabi/14.2.0/include
# Compiler flags
CFLAGS		+= -Wall -Werror --std=gnu99 -O0 -g
CFLAGS		+= -mcpu=cortex-m7 -mthumb
CFLAGS		+= -mfloat-abi=hard -mfpu=fpv5-d16
CFLAGS		+= -fdata-sections -ffunction-sections
CFLAGS		+= -funsigned-char -funsigned-bitfields
CFLAGS		+= $(INCLUDES) $(DEFINES)
#CFLAGS += --sysroot=$(ARM_GCC_PATH)/arm-none-eabi
CFLAGS += --sysroot=/Applications/ArmGNUToolchain/14.2.rel1/arm-none-eabi
CFLAGS += -DTEST_LOGGING

# Linker flags
LDFLAGS		+= -mcpu=cortex-m7 -mthumb
LDFLAGS		+= -mfloat-abi=hard -mfpu=fpv5-d16
LDFLAGS		+= -Wl,--gc-sections
LDFLAGS		+= -T $(DEVICEDIR)/memory_map.ld

# Detect the operating system for operating system specific commands
ifeq ($(OS),Windows_NT)
	RMCOMMAND = if exist "$(BUILDDIR)" rmdir /s /q "$(BUILDDIR)"
	MKDIRCOMMAND = if not exist "$(BUILDDIR)" mkdir "$(BUILDDIR)"
	PRINTCOMMAND = echo $@ compiled successfully
else
	RMCOMMAND = if [ -d "$(BUILDDIR)" ]; then rm -rf $(BUILDDIR); fi
	MKDIRCOMMAND = if [ ! -d "$(BUILDDIR)" ]; then mkdir $(BUILDDIR); fi
	PRINTCOMMAND = printf "\033[0;32m%-15s %s\n\033[0m" $@ ☑
endif

.PHONY: all all_upload build $(MKDIR) size upload

# Default build command with no upload
all: clean build size

# Default build command plus upload
all_upload: clean build size upload

# All the build files required to generate the firmware file
build: $(MKDIR) $(BUILDDIR)/main_fw.elf $(BUILDDIR)/main_fw.hex $(BUILDDIR)/main_fw.bin $(BUILDDIR)/objdump.asm

# Retrieve the size of the firmware file
size: $(BUILDDIR)/main_fw.elf
	@echo --- main_fw Size ---
	@$(SIZE) -t $^

# Cleaning the build directory
clean:
	@echo --- Cleaning build directory ---
	@$(RMCOMMAND)
	@echo --- Build directory cleaned ---

# Uploading the firmware file to the board
upload:
	@echo --- Uploading to board ---
	openocd -f $(INTERFACEDIR)/${DBGCFG} -c "source [find $(TARGETDIR)/atsamv.cfg]" -c init -c "reset init" -c halt -c "program $(BUILDDIR)/main_fw.elf verify" -c reset -c exit
	@echo --- main_fw uploaded successfully ---


ifeq ($(shell uname), Linux)
lsp:
	@echo -- Generate LSP data --
	@if command -v bear > /dev/null; then \
		bear -- make; \
	else \
		echo "Bear is not installed, please install it."; \
	fi
endif

# Rule for making the .elf file
$(BUILDDIR)/main_fw.elf: $(BUILDDIR)/startup_same70.o $(BUILDDIR)/main.o
	@$(CC) $(LDFLAGS) $(addprefix $(BUILDDIR)/,$(notdir $(wildcard $(BUILDDIR)/*))) -o $(BUILDDIR)/main_fw.elf

#Rule for making the .hex file
$(BUILDDIR)/main_fw.hex: $(BUILDDIR)/main_fw.elf
	@$(OBJCOPY) -O ihex $(BUILDDIR)/main_fw.elf $(BUILDDIR)/main_fw.hex
	
#Rule for making the .bin file
$(BUILDDIR)/main_fw.bin: $(BUILDDIR)/main_fw.elf
	@$(OBJCOPY) -O binary $(BUILDDIR)/main_fw.elf $(BUILDDIR)/main_fw.bin

#Rule for making the .asm file	
$(BUILDDIR)/objdump.asm: $(BUILDDIR)/main_fw.elf
	@$(OBJDUMP) -D $(BUILDDIR)/main_fw.elf > $(BUILDDIR)/objdump.asm

#Rule for making the main.o file
$(BUILDDIR)/main.o: $(SRCDIR)/main.c $(DRIVERS) $(SRCS)
	@$(CC) $(CFLAGS) -c $(SRCDIR)/main.c -o $@

#Rule for making the src folder .o files excluding main.o
$(SRCS):
	@$(CC) $(CFLAGS) -c $(SRCDIR)/$@.c -o $(BUILDDIR)/$@.o
	@$(PRINTCOMMAND)

#Rule for making all the driver .o files
$(DRIVERS):
	@$(CC) $(CFLAGS) -c $(DRIVERSDIR)/$@/$@.c -o $(BUILDDIR)/$@.o
	@$(PRINTCOMMAND)

#Rule for making the startup .o file
$(BUILDDIR)/startup_same70.o: $(DEVICEDIR)/startup_same70.c
	@$(CC) $(CFLAGS) -c $^ -o $@

#Rule for making the build directory command
$(MKDIR):
	@$(MKDIRCOMMAND)
