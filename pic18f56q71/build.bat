cls
@echo ---- Beginning Build ----
@echo off

xc8-cc -mcpu=pic18f56q71 -O0 -I lib/ main.c lib/load_switch/load_switch.c lib/adc/adc.c lib/config/config.c lib/boost/boost.c lib/hostcomm/hostcomm.c lib/i2c_host/i2c_host.c lib/motortach/motortach.c -o FW_PIC.hex
::For boost convertor, add the respective folder in the above line
del *.cmf *.d *.elf *.hxl *.p1 *.s *.sdb *.sym *.lst *.o *.rlf
:: Replace del with rm -f for mac
::Alternate: Remove-Item *.cmf *.d .... (For PowerShell)

xc8-cc -mcpu=pic18f56q71 -O0 \
-I lib/ \
-I mcc_generated_files/ \
-I mcc_generated_files/i2c_host/ \
-I mcc_generated_files/system/ \
main.c \
lib/load_switch/load_switch.c \
lib/adc/adc.c \
mcc_generated_files/system/src/system.c \
mcc_generated_files/system/src/pins.c \
mcc_generated_files/system/src/interrupt.c \
mcc_generated_files/system/src/clock.c \
mcc_generated_files/system/src/config_bits.c \
mcc_generated_files/i2c_host/src/i2c1.c \
-o FW_PIC.hex


::For Powershell users, run this instead
xc8-cc -mcpu=pic18f56q71 -O0 `
-I lib/ `
-I mcc_generated_files/ `
-I mcc_generated_files/i2c_host/ `
-I mcc_generated_files/system/ `
main.c `
lib/load_switch/load_switch.c `
lib/adc/adc.c `
mcc_generated_files/system/src/system.c `
mcc_generated_files/system/src/pins.c `
mcc_generated_files/system/src/interrupt.c `
mcc_generated_files/system/src/clock.c `
mcc_generated_files/system/src/config_bits.c `
mcc_generated_files/i2c_host/src/i2c1.c `
-o FW_PIC.hex


