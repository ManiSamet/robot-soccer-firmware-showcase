# atsame70q21
This is the repo for the main microcontroller on the robots.

This microcontroller is connected to components below and can control all the functionalities related to these peripheral boards

- Brush-less DC (BLDC) Motor Daughter Cards 
- DC Motor Daughter Card
- Power Management of Daughter Cards
- RF Daughter Card
- Sensor Daughter Card
- Kicker Daughter Card
- LEDs
- 2 three-pin connectors

More information about this microcontroller can be found at this [link](https://www.microchip.com/en-us/product/atsame70q21)

Please follow the instructions under firmware/README.md to setup your environment before following the instructions below

## Tasks
Below are the tasks that you can execute to Build, Upload, and Clean the atsame70q21 firmware. All tasks has to be performed under the general firmware directory.
Alternatively you can navigate under atsame70q21 directory and run the alternate commands below for the same action

Command | Alternate Command | Action
--- | --- | ---
Build atsame70q21 FW |  make all | Builds the firmware for atsame70q21 
Build & Upload atsame70q21 FW | make all_upload | Builds and uploads the firmware for atsame70q21 
Upload atsame70q21 FW | make upload | Uploads the firmware for atsame70q21 
Clean atsame70q21 FW | make clean | Removes the build directory under atsame70q21 

Note: To flash to the SAM E70 Xplained Evaluation Kit, you must redefine the DBGCFG variable to point to dev.cfg

`make {command} DBGCFG=dev.cfg`

Ensure debugger is found: `openocd -f device/interface/dev.cfg`


## Debugging
Open your VSCode folder under the general firmware directory. After writing your code, make sure to build and upload your code on to the atsame70q21 as instructed above

On left hand-side of your VSCode IDE, click on the play button with bug on it ![VSCode Debugging](images/VSCodeDebug.png "VSCode Debugging")

Execute "atsame70q21 FW debug" and debug like any other code

For both Tasks and Debugging you have to have the motherboard powered on through USB cable, marked as 1 in image below, or battery, and have the debugging tool connected
to the debugging port of atsame70q21 shown as number 2 in image below.

![ATSAME70Q21 Connections](images/atsame70q21.jpg "ATSAME70Q21 Connections"){ width=35% }

## Directories

- device
    - Includes all the files related to atsame70q21 and its peripherals
    - Includes all the files related to debugging and OpenOCD
- drivers
    - All of the libraries written by SFURS firmware team are under this directory
    - These files are mostly to activate a peripheral block or interact with the microcontroller registers
    - They don't include any algorithmic based or functional code of the robot
- inc
    - This directory includes all the header files that are required for firmware that are not part of drivers directory
- src
    - This directory includes all the source files that are required for firmware that are not part of drivers directory
- Makefile
    - This file includes all the commands to build, upload, and clean the firmware code for atsame70q21

### Drivers

- delay
    - Driver for creating delays throughout the firmware
- kinetic
    - Driver for controlling the speed and direction of the motors on the robot
    - To control both BLDC and DC motors as well as servo motors
- led
    - To control the LEDs on the robot
- pio
    - General purpose I/O control
- power
    - Power management for both BLDC and DC motor daughter cards as well as the kicker daughter card
    - This driver is needed to activate and control the power available to the mentioned daughter cards
- pwm
    - Pulse Width Modulation (pwm) driver
    - PWM is to control the speed of BLDC and DC motors as well as activating the kicker circuit
- rf_board
    - Code that handles the radio module messaging
- rtt
    - Driver to utilize the Real Time Timer block on the microcontroller
- sensor_board
    - Code that handles the accelerometer and gyroscope readings
- spi
    - Driver to activate and utilize the SPI block on the microcontroller
- spi_bb
    - Driver to create our own SPI communication protocol for more numbers of SPI peripherals that we have
    - This driver uses the bit-bang method to handle the SPI communication
- timer
    - To activate and control the timer block on the microcontroller
- uart
    - Used to activate the serial bus communication protocol on the microcontroller
    - This is used for monitoring the messages coming out of the atsame70q21