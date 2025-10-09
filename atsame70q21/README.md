# atsame70q21
This is the repo for the main microcontroller on the robots.

My contributions to the firmware written for this microcontroller have been for the following external daughter cards below and the mcu's ability control all the functionalities related to these peripheral boards.

- Brush-less DC (BLDC) Motor Daughter Cards 
- Aux daughter card, BLDC Motor controlling the dribbler
- Power Management of Daughter Cards
- RF Daughter Card
- Kicker Daughter Card
- Scheduling and execution model

## Directories

- device
    - Includes all the files related to atsame70q21 and its peripherals.
    - Includes all the files related to debugging and OpenOCD.
- drivers
    - All of the libraries I led or contributed to for variious peripherals.
    - These files primarily handle activating peripheral blocks or interacting directly with microcontroller registers.

- inc
    - This directory includes all the header files that are required for firmware that are not part of drivers directory.
- src
    - This directory includes all the source files that are required for firmware that are not part of drivers directory.
    - Includes Unit testing code for the different drivers tested on the SAME70 evaluation board.
- Makefile
    - This file includes all the commands to build, upload, and clean the firmware code for atsame70q21.

### Drivers

- delay
    - Driver for creating delays throughout the firmware.
- interrupts
    - Driver for pio and UART interrupts, includes interrupt handling.
- kinetic
    - Driver for controlling the speed and direction of the motors on the robot.
    - Includes Kicker & Chipper firmware to control the charge to the capacitor and discharge through the solenoid. 
    - To control the BLDC motors.
- pio
    - General purpose I/O control.
- LoRa
    - Driver code for the RFM95 Radio Frequency module, containing SX1276 transceiver chip, uses SPI.
- power
    - Power management for both BLDC and DC motor daughter cards as well as the kicker daughter card.
    - This driver is needed to activate and control the power available to the mentioned daughter cards.
- pwm
    - Pulse Width Modulation (pwm) driver.
    - PWM is to control the speed of BLDC and DC motors as well as activating the kicker circuit.
- spi
    - Driver to activate and utilize the SPI block on the microcontroller.
- uart
    - Used to activate the serial bus communication protocol on the microcontroller.
    - This is used for monitoring the messages coming out of the atsame70q21.
    - UART communication is done via the samd21j18a MCU.