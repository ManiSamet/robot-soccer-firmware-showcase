# Firmware
This is the main repo for the [SFU Robot Soccer Club](https://www.sfurobotsoccer.com)

## General Environment Instructions
This section shows you all the tools that you need for programming and debugging the robots as well as instructions on how to use the firmware directory

## Coding Guidelines and Tutorials
- [Git Tutorial](http://rogerdudler.github.io/git-guide/)
- [C/C++ Coding style](https://github.com/MaJerle/c-code-style)
- [Doxygen Guidelines](https://www.doxygen.nl/manual/docblocks.html)
- [Makefile Tutorial](https://makefiletutorial.com/)
- [Debugging in VSCode - launch.json](https://code.visualstudio.com/docs/cpp/launch-json-reference)
- [Tasks in VSCode - tasks.json](https://code.visualstudio.com/docs/editor/tasks)

### VSCode Extensions
- `Required`
    1. C/C++
    2. Cortex_Debug
    3. Todo Tree
    4. Serial Monitor
- `recommended`
    1. Arm Assembly 
    2. Bracket Pair Colorization Toggler 
    3. Code Spell Checker
    4. Doxygen Documentation Generator 
    5. GitLens - Git supercharged

### Windows
1. Install git - This is our version control software
    1. You can download git for your windows machine from [here](https://gitforwindows.org)
    2. After installing git used the commands in next steps to clone the firmware directory onto your system
    3. Open powershell, preferably in your VSCode terminal, and navigate to the directory that you want the files to be downloaded to
    4. Type in the command: git clone https://gitlab.com/sfurs/firmware
    5. If your are prompted to put in your email address and name for the first time, put the email addressed that you got access to for gitlab and use your first name plus initial of your last name
    6. This should have downloaded the firmware directory with all of it files on your computer
2. Install GNU make - This is the tool that we use to compile our code
    1. You can download make for your windows machine from [here](https://gnuwin32.sourceforge.net/packages/make.htm), use the "setup" link in front of "Complete package, except sources"
    2. After installing the application, add the application to your path under environment variables. The path should look like this **C:\Program Files (x86)\GnuWin32\bin** and its at your installation directory
    3. For instructions on how to add variable to environment on windows you can refer to [here](https://www.computerhope.com/issues/ch000549.htm)
3. Install GNU Arm Embedded Toolchain - atsame70q21 is an ARM based microcontroller and we need this toolchain to compile our code
    1. You can download arm tool chain from [here](https://developer.arm.com/downloads/-/gnu-rm). Download "gcc-arm-none-eabi-10.3-2021.10-win32.exe" for your windows machine.
4. Install openocd(Open On-Chip Debugger) - We use this tool to program the microcontrollers and debug the code
    1. You can download openocd from [here](https://openocd.org/pages/getting-openocd.html)
    2. Similar to GNU make tool, you have to openocd to environment variables. The path should look like this **C:\Program Files (x86)\openocd-20230712\OpenOCD-20230712-0.12.0\bin** and its at your installation directory
5. Modifying files
    1. under the .vscode/launch.json file change the path for both "serverpath" and "armToolchainPath" to the correct paths installed on your system. For server path use your openocd path from step 4 and for armToolchainPath use your GNU Arm Embedded Toolchain path from step 3

### Linux
1. Install git - This is our version control software
    1. You can use command "sudo apt-get install git" in terminal to install git on your linux machine
    2. Rest of the steps are similar to step 1 of windows instructions
2. Install GNU make - This is the tool that we use to compile our code
    1. You can use command "sudo apt-get install make" in terminal to install make on your linux machine
3. Install GNU Arm Embedded Toolchain - atsame70q21 is an ARM based microcontroller and we need this toolchain to compile our code
    1. You can download arm tool chain from [here](https://developer.arm.com/downloads/-/gnu-rm). Download "gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2 " for your linux machine.
    2. You have to manually add this application to the $PATH of your linux machine. You can follow the instructions [here](https://linuxize.com/post/how-to-add-directory-to-path-in-linux/) to do so.
4. Install openocd(Open On-Chip Debugger) - We use this tool to program the microcontrollers and debug the code
    1. Follow the git installation commands from [here](https://openocd.org/pages/getting-openocd.html)
5. Allow USB access permission for using the debugger
    1. You have to allow your machine to access the connected USB devices. You can follow the instructions from [here](https://arm-software.github.io/CMSIS_5/DAP/html/dap_install.html)

### MacOS (ARM Chips)
0. Install Homebrek [follow this guide](https://docs.brew.sh/Installation).
1. Install git - This is our version control software
    1. You can use command **`brew install git`** in terminal to install git on your Mac Machine.
2. Install GNU make - This is the tool that we use to compile our code.
    1. You can use command **`brew install make`** in terminal to install make on your Mac Machine.
3. Install GNU Arm Toolchain - atsame70q21 is an ARM based microcontroller and we need this toolchain to compile our code
    1. You can download arm tool chain from [here](https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads). Download `arm-gnu-toolchain-xx.x.rel1-darwin-arm64-aarch64-none-elf.tar.xz` for your Mac Machine.
    2. You have to manually add this application to the $PATH of your Mac Machine (run commands below, make sure versions matches with step 3.1).
        - `tar xjf arm-gnu-toolchain-xx.x.rel1-darwin-arm64-arm-none-e`
        - `sudo mv arm-gnu-toolchain-xx.x.rel1-darwin-arm64-arm-none-e /usr/local/`
        - `echo 'export PATH="/usr/local/arm-gnu-toolchain-xx.x.rel1-darwin-arm64-arm-none-e/bin:$PATH"' >> ~/.zshrc`
        - `source ~/.zshrc`
        - `arm-none-eabi-gcc --version`
4. Install openocd(Open On-Chip Debugger) - We use this tool to program the microcontrollers and debug the code
    1. You can use command **`brew install openocd`** in terminal to install make on your Mac Machine.

## Directories

- .vscode
    - Includes the .json files that are required for running tasks and debugging in VSCode IDE
- atsame70q21
    - Includes the firmware for the atsame70q21
- pic18f14q40
    - Includes the firmware for the pic18f14q40