CC = xc8-cc
CFLAGS = -mcpu=pic18f56q71 -O0 -I $(INCLUDE)
OUT_DIR = build
INCLUDE = lib/
MKPATH  =   mkdir $(@D)

SRCS = main.c \
       lib/load_switch/load_switch.c \
       lib/adc/adc.c \
       lib/config/config.c \
       lib/boost/boost.c \
       lib/hostcomm/hostcomm.c \
       lib/i2c_host/i2c_host.c \
       lib/motortach/motortach.c

# Cross-platform handling
ifeq ($(OS),Windows_NT)
	RMCOMMAND = if exist "$(OUT_DIR)" rmdir /s /q "$(OUT_DIR)"
	MKDIRCOMMAND = if not exist "$(OUT_DIR)" mkdir "$(OUT_DIR)"
	MKDIRBUILD = if not exist "$(dir $@)" mkdir "$(dir $@)"
	PRINTCOMMAND = echo $@ compiled successfully
else
	RMCOMMAND = if [ -d "$(OUT_DIR)" ]; then rm -rf $(OUT_DIR); fi
	MKDIRCOMMAND = if [ ! -d "$(OUT_DIR)" ]; then mkdir -p $(OUT_DIR); fi
	PRINTCOMMAND = echo $@ compiled successfully
	MKDIRBUILD = if [ ! -d "$(dir $@)" ]; then mkdir -p "$(dir $@)"; fi
endif

P1S = $(patsubst %.c, $(OUT_DIR)/%.p1, $(SRCS))

all: clean build_hex upload

build_hex: $(OUT_DIR) $(OUT_DIR)/FW_PIC.hex

$(OUT_DIR)/%.p1: %.c
	$(MKDIRBUILD)
	$(CC) $(CFLAGS) -c $< -o $@
	$(PRINTCOMMAND)

$(OUT_DIR)/FW_PIC.hex: $(P1S)
	$(CC) $(CFLAGS) $^ -o $@
	$(PRINTCOMMAND)

$(OUT_DIR):
	$(MKDIRCOMMAND)

clean:
	$(RMCOMMAND)

upload:
	ipecmd -TPSNAP -P18F56Q71 -I -E -C -F"./build/FW_PIC.hex" -M -OL