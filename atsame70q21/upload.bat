echo off
cls
echo --- Uploading to board ---
echo.

sam-ba -p usb -b same70-xplained -a internalflash -c write:build/main_fw.bin
sam-ba -p usb -b same70-xplained -a internalflash -c verify:build/main_fw.bin
sam-ba -p usb -b same70-xplained -a bootconfig -c writecfg:bootmode:flash
sam-ba -p usb -b same70-xplained -a reset

::sam-ba -p serial:COM24 -b same70-xplained -a internalflash -c write:build/FW_SAM.bin
::sam-ba -p serial:COM24 -b same70-xplained -a internalflash -c verify:build/FW_SAM.bin
::sam-ba -p serial:COM24 -b same70-xplained -a bootconfig -c writecfg:bootmode:flash
::sam-ba -p serial:COM24 -b same70-xplained -a reset