# Mani Samet – SFU Robot Soccer Firmware
This repository showcases my contributions to SFU Robot Soccer Club's firmware team, in my roles as Firmware Team Lead and Firmware Engineer. 

**Note**: *The original firmware repository is privately hosted on GitLab, and it is currently only accessible to members of the club.*
[SFU Robot Soccer Club Firmware](https://gitlab.com/sfurs/firmware.git)

## Project Overview
The firmware project is designed for autonomous soccer playing robots, aiming to compete internationally in the **RoboCup Small Size League Division**. 

At a top level, the robots must be able to wirelessly receive commands from the team's **basestation** with instructions to move, kick, and dribble in real-time, without having centralized information of the game-state. 
- Images showcasing the hardware revision that were used: [Images](images).

## Project Explanations & My Contributions
### RF Communication (Basestation <-> Robots)
- The wireless communication is initiated from the **SAME70 development board, the basestation**. It receives command packets from the software agent **serially over UART**, containing commands for movement velocity, kicking power level, and dribbling speed. These instructions are ID'd for each robot and must be buffered in software. 
- The basestation sends this data over SPI to the **RF transceiver,** [RFM95](https://cdn.sparkfun.com/assets/a/9/6/1/0/RFM95W-V2.0.pdf$0) breakout board for the **SX1276 Transceiver module**. The SX1276 chip uses **LoRa (Long Range) wireless communication**. It was chosen due to its modulation technique and several kilometer range, perfect for our application. 
- Since the transceiver chip and microcontroller are both the same on the Robot and basestation hardware, the lora driver code can be reused.
#### Main Loop Architecture
-  Basestation:
    - The received command packets on the basestation are handled using a UART Interrupt Handler. The basestation receives these packets at roughly **60Hz**. Additionally, the transmission of these packets over SPI are done in the basestation superloop.
- Robot:
    - wirelessly receiving the packets is also handled in the robot superloop. 

**My Contribution:** Led and oversaw the development of the wireless communication system, from architecture to the implementation. Namely:
- Overseeing the integration between the basestation <-> robot firmware to ensure reliable real-time command transmission
- Verifying and debugging the [`SPI` driver ](firmware/atsame70q21/drivers/spi/) used between the MCU and SX1276
- Writing portions of the [`lora` driver](firmware/atsame70q21/drivers/lora/), including the configuration and process commands' implementation [`Basestation Entry`](firmware/atsame70q21/src/basestation.c).


## Kicker & Chipper 
- The kicking and chipping operations are all controlled from that [`atsame70q21`](firmware/atsame70q21/) microcontroller.
- Firmware must first control the electronic load switching to power the kicker daughter card with 12V, limitting the large surge of current to the high-capacitor circuit.
- Digital signals are then outputted to begin the charging of the capacitor. The charging of the capacitor can be monitored from firmware as a **PWM** like signal. 
- Once the charging is finished, digital signals controlling the discharge of the capacitor are then set to discharge through the coils of the solenoid connected to the capacitor. Chipper and Kicker have separate solenoids connecting to the capacitor.

**My Contribution:** Oversaw and implemented the kicker/chipper logic in [`kinetic folder`](firmware/atsame70q21/drivers/kinetic/), as-well as the power delivery firmware in [`power folder`](firmware/atsame70q21/drivers/power/). 
- Implemented and tested the state-based charging and reading of the capacitor voltage in real-time for accurate kicking/chipping voltage. 
- This implementation using a pio interrupt handler on the pwm reading digital pin.


## BLDC Motor Drivers
- The four 24V rated motors on the robot are controlled by a three-phase BLDC controller [A3930](https://www.allegromicro.com/~/media/files/datasheets/a3930-1-datasheet.ashx$0). This motor controller is located on each BLDC motor daughter card, **controlled** by the atsame70q21 microcontroller, and each **supervised** by a **pic18f56q71** microcontroller. 
- The PWM and direction given to the BLDC controller are given by the atsame70q21. This is located in [`kinetic folder`](firmware/atsame70q21/drivers/kinetic/). The PWM block driver code is located in [`PWM folder`](firmware/atsame70q21/drivers/pwm/).
- The startup, load switch, boost converster, and I2C communication with the controller are done by the supervisor, [`pic18f56q71`](firmware/pic18f56q71/lib). 
    - Driver code for communicating to the digital I/O on the controller for different driving modes (Coast, Brake, Mode, etc) are done via [`I2C`](firmware/pic18f56q71/lib/i2c_host).

**My Contribution:** Led/contributed to the porting of this firmware from the previous hardware revision, as-well as developing new futures such as I2C communication: supervisor <-> BLDC controller, and load switching.

## UART Driver (samd21 <-> atsame70q21)
* In order to communicate the logged messages from the atsame70q21, the motherboard's UART comms is done via the secondary mcu, [`samd21`](firmware/samd21/). 
-  It also runs the FreeDAP firmware, which enables programming the ATSAME70 via the debug access port over USB.

**My Contribution:** Ported the UART Driver firmware to the current revision (REV D) to allow for UART communication with the motherboard.


## Real-Time Scheduler(Planned, Not Used)
While figuring out a way to meet the timing constraint of **receiving a packet at 60 hz**, a hardware timer based scheduler was thought of and minimally implemented. By using the Real-Time Timer on the atsame70q21, different software timer "APIs" can take advantage of timer interrupts on the RTT, such as periodic, one-shot, and wait-until software timers. When declared on a specific timer tick, timer would be called using callback functions for any task that the robot has to do. 
- **Why not used:**
    - The tasks that the atsame70q21 perform do not halt the CPU for very long time due to the clock speed of the mcu.
    - Real Time Timer speed is at maximum able to run at 32 KHz, not allowing for very fast task transition (latency).
    - FreeRTOS will be used for the next version of Robots in order to take advantage of it's tick timer. 
## Directories
- .vscode
    - Includes the .json files that are required for running tasks and debugging in VSCode IDE
- atsame70q21
    - Includes the firmware for the atsame70q21.
    - The main MCU in charge of controlling all robotic operations in real-time.
    - More information about this microcontroller can be found at this [link](https://www.microchip.com/en-us/product/atsame70q21).
- pic18f56q71
    - Includes the firmware for the pic18f56q71.
    - The MCU supervising the four BLDC motor controllers.
    - More information about this microcontroller can be found at this [link](https://www.microchip.com/en-us/product/pic18f56q71).
- samd21
    - Includes the firmware for the samd21j18a.
    - Acts as the secondary MCU responsible for programming the ATSAME70Q21 via SWD and handling UART.
    - More information about this microcontroller can be found at this [link](https://www.microchip.com/en-us/product/atsamd21j18).