##############################################################################
BUILDDIR = build
BIN = FW_SAMD21

##############################################################################
.PHONY: all clean size disasm

PREFIX = arm-none-eabi

CFLAGS += -W -Wall -Wextra --std=gnu11 -O0
CFLAGS += -fno-diagnostics-show-caret
CFLAGS += -fdata-sections -ffunction-sections
CFLAGS += -funsigned-char -funsigned-bitfields
CFLAGS += -mcpu=cortex-m0plus -mthumb
CFLAGS += -MD -MP -MT $(BUILDDIR)/$(*F).o -MF $(BUILDDIR)/$(@F).d
CFLAGS += -flto -specs=nano.specs -specs=nosys.specs

LDFLAGS += -mcpu=cortex-m0plus -mthumb
LDFLAGS += -Wl,--gc-sections
LDFLAGS += -Wl,--script=../linker/samd21j18.ld
LDFLAGS += -flto
LDFLAGS += -specs=nano.specs -specs=nosys.specs

INCLUDES += \
  -I../include \
  -I..

SRCS += \
  ../adc.c \
  ../dap.c \
  ../dmac.c \
  ../tc3.c \
  ../usart.c \
  ../usb_descriptors.c \
  ../usb.c \
  ../main.c \
  ../startup_samd21.c

DEFINES += \
  -D__SAMD21J18A__ \
  -DDONT_USE_CMSIS_INIT \
  -DF_CPU=48000000

CFLAGS += $(INCLUDES) $(DEFINES)

OBJS = $(addprefix $(BUILDDIR)/, $(notdir %/$(subst .c,.o, $(SRCS))))

all: clean $(BUILDDIR)/$(BIN).elf $(BUILDDIR)/$(BIN).hex $(BUILDDIR)/$(BIN).bin disasm size

$(BUILDDIR)/$(BIN).elf: $(OBJS)
	@echo Linking: $@
	@$(PREFIX)-gcc $(LDFLAGS) $(OBJS) $(LIBS) -o $@

$(BUILDDIR)/$(BIN).hex: $(BUILDDIR)/$(BIN).elf
	@echo Creating .elf file: $@
	@$(PREFIX)-objcopy -O ihex $^ $@

$(BUILDDIR)/$(BIN).bin: $(BUILDDIR)/$(BIN).elf
	@echo Creating .bin file: $@
	@$(PREFIX)-objcopy -O binary $^ $@

%.o:
	@echo Compiling source file: $@
	$(PREFIX)-gcc $(CFLAGS) $(filter %/$(subst .o,.c,$(notdir $@)), $(SRCS)) -c -o $@

size: $(BUILDDIR)/$(BIN).elf
	@echo size:
	@$(PREFIX)-size -t $^

clean:
	@echo Cleaning build directory
	@cmd /c if exist $(BUILDDIR) del /s /q $(BUILDDIR)
	@cmd /c if not exist $(BUILDDIR) mkdir $(BUILDDIR)

disasm:
	@arm-none-eabi-objdump -D $(BUILDDIR)/$(BIN).elf > $(BUILDDIR)/$(BIN).asm

-include $(wildcard $(BUILDDIR)/*.d)

