echo off
cls
echo --- Uploading to board ---
echo.

openocd -f interface/stlink.cfg -c "set CPUTAPID 0x0bc11477; source [find target/at91samdXX.cfg]" -c init -c "reset init" -c halt -c "at91samd chip-erase" -c "program build/FW_SAMD21.hex verify" -c reset -c exit