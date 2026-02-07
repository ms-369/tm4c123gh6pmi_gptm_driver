| Version  | Change  |
|---|---|
| v0.3 | Implemented timer driver and tested with a state machine application |
| v0.2 | Implemented GPIO driver and tested with onboard red LED |
| v0.1 | Implemented start-up phase along with a blinky program for testing purposes |


## Table of Contents
  - [Table of Contents](#table-of-contents)
  - [Project Status](#project-status)
    - [Completed Phases:](#completed-phases)
      - [Start-up](#start-up)
      - [GPIO Driver](#gpio-driver)
      - [Timer Driver](#timer-driver)
      - [Upcoming Phases:](#upcoming-phases)
  - [Getting Started](#getting-started)
    - [Dependencies](#dependencies)
    - [Building](#building)
    - [Running Tests](#running-tests)
    - [Usage](#usage)
  - [GPIO Driver (Phase 2)](#gpio-driver-phase-2)
    - [Implemented Components](#implemented-components)
      - [Data Structures](#data-structures)
      - [Enumerations](#enumerations)
      - [Macros](#macros)
      - [APIs Implemented](#apis-implemented)
    - [Testing](#testing)
  - [Timer Driver (Phase 3)](#timer-driver-phase-3)
    - [Implemented Components](#implemented-components-1)
      - [Data Structures](#data-structures-1)
      - [Enumerations](#enumerations-1)
      - [Macros](#macros-1)
      - [APIs Implemented](#apis-implemented-1)
    - [Testing](#testing-1)
  - [Further Reading](#further-reading)
  - [Author](#author)


---

## Project Status

### Completed Phases:
#### Start-up  
- Implemented vector table, reset handler, and initial hardware setup on TM4C123GH6PMI  
- Main function blinks the red LED to demonstrate successful initialization  

#### GPIO Driver
- A complete GPIO driver was implemented, including data structures, enums, macros, and GPIO APIs.
- Testing performed using onboard LEDs.

#### Timer Driver
- A complete timer driver was implemented, including data structures, enums, macros, and timer APIs.
- Testing performed using onboard LEDs and timer.
  
#### Upcoming Phases:
1. UART Driver
2. LIN Driver
3. LIN Application

---
## Getting Started

### Dependencies

- **Hardware:**  
  - TM4C123GH6PMI mircrocontroller
  - Logic analyzer, USB cables, LEDs, push buttons as needed  

- **Software:**  
  - GCC toolchain for ARM Cortex-M  
  - GDB debugger  
  - Make (build system)  
  - Optional: IDEs like Keil, IAR, or VSCode with Cortex plugins  

- **Documentation:**  
  - Microcontroller reference manuals  
  - Compiler and linker manuals  
  - Board user manual

> *Note:* Ensure your environment is set up with cross-compilation tools and your PATH includes the GCC binaries. In case of windows you will need to install [cygwin](https://www.cygwin.com/install.html)  first.

---

### Building

Use the provided Makefile for building. 
* Build firmware and generate binaries:
  ```
  make build
  ```
* Clean build artifacts:
  ```
  make clean
  ```
* Full cycle (clean, build):
  ```
  make all
  ```
* To Flash first you need to install the manufacturer's flashing tool, in this case its [LM FLASH PROGRAMMER](https://www.ti.com/tool/LMFLASHPROGRAMMER)
### Running Tests

At present, manual hardware verification is used (e.g., red LED blinking on startup). Automated unit testing is planned for future phases.


### Usage

Once flashed, the device runs startup code and jumps to main(), that blinks the onboard red LED, demonstrating successful initialization.

Future phases will add driver APIs and applications interfacing with hardware peripherals and serial terminals.

**[Back to top](#table-of-contents)**

## GPIO Driver (Phase 2)
This phase introduces a modular and reusable GPIO driver for TM4C123GH6PMI.
### Implemented Components
#### Data Structures
1. ``GPIO_Regs``   : Maps GPIO hardware registers
2. ``GPIO_Config`` : Stores configuration for each pin

#### Enumerations
1. ``GPIO_Port`` : Port A to F
2. ``GPIO_Pins`` : Pin 0  to pin 7
3. ``GPIO_Mode`` : Input or output mode
4. ``GPIO_Error`` : 0(SUCCESS) to 15

#### Macros
1. ``Base addresses`` : Base address of ports, clock
1. ``Register offsets`` : Register offsets of each port
1. ``Bit offsets`` : To access each  bit
1. ``Mask values`` : Pins masked addresses for each port

#### APIs Implemented
All return type: ``GPIO_ERROR``

1. ``gpio_initGpioPort`` : Initializes GPIO port
2. ``gpio_digitalToggle`` : Toggles pin state
3. ``gpio_digitalWrite`` : Writes 0/1 to output pin
4. ``gpio_digitalRead`` : Reads input pin state
5. ``gpio_interruptCallback`` : Called on an interrupt

### Testing
Verified GPIO output using onboard red LED. Onboard LED mapping was read from the boards user manual, which in his case is Tiva C Series TM4C123G.

## Timer Driver (Phase 3)
This phase implements a timer driver for the TM4C123GH6PMI microcontroller, supporting both 16/32-bit timers and 32/64-bit wide.
### Implemented Components
#### Data Structures
1. ``gptm_Regs``   : Maps Timer hardware registers
2. ``gptm_Config`` : Stores configuration for each timer

#### Enumerations
1. ``gptm_SelectTimer`` : Timer module to use (TIMER0–TIMER5 or WTIMER0–WTIMER5)
2. ``gptm_Channel`` : Channel A or Channel B or Both channels
3. ``gptm_Mode`` : One-shot, periodic
4. ``gptm_CountDirection`` : COUNT_DIR
5. ``gptm_Cfg`` : Split or concatination
6. ``gptm_ERROR``: 16 to 31

#### Macros
1. ``Base addresses`` : Base address of timers, clocks
1. ``Register offsets`` : Register offsets of each timer
1. ``Bit offsets`` : To access each  bit
1. ``Mask values`` : Register's bits masked addresses for each timer

#### APIs Implemented
All return type: ``GPIO_ERROR``

1. ``gptm_initTimer`` : Initializes GPTM timer
2. ``gptm_startTimer`` : Starts timer
3. ``gptm_blockingDelay`` : For polling
4. ``gptm_interruptCallback`` : Called on an interrupt
5. ``gptm_convertSecToTicks`` : Converts Seconds to ticks
6. ``gptm_validateConfiguration`` : Helper function that validates configuration
7. ``gptm_enableClockForTimer`` : Helper function to enable clock for selected timer
8. ``gptm_reloadTimer`` : Reloads timer with new load value


### Testing
Verified via application-level state machine controlling system behavior. The state machine coordinates GPIO inputs (SW1, SW2), timer events, and LED outputs. State transitions are triggered by GPIO and GPTM interrupts, while state execution is handled in the main loop.



## Further Reading

* [TM4C123GH6PMI Datasheet](https://www.ti.com/lit/ds/symlink/tm4c123gh6pm.pdf)
* [ARM Cortex-M4 Technical Reference Manual](https://developer.arm.com/documentation/dui0553/a/)

**[Back to top](#table-of-contents)**


## Author

* **Mariyam Shahid** 

**[Back to top](#table-of-contents)**
