# MCX Reusable Peripheral Drivers in C

Reusable bare-metal C drivers and example applications for the **NXP FRDM-MCXC444** development board, based on the MCXC444 Arm Cortex-M0+ microcontroller. The repository currently includes table-driven GPIO and GPIO interrupt drivers, with separate polling and interrupt-driven button/LED applications.

## Table of Contents

- [About the Project](#about-the-project)
  - [Key Features](#key-features)
  - [Technical Details](#technical-details)
- [Peripheral Drivers](#peripheral-drivers)
- [Example Applications](#example-applications)
- [Project Status](#project-status)
- [Getting Started](#getting-started)
  - [Getting the Source](#getting-the-source)
- [Requirements](#requirements)
  - [Dependencies](#dependencies)
- [Build](#build)
- [Debug](#debug)
- [Running Tests](#running-tests)
- [Usage](#usage)
- [Release Process](#release-process)
- [How to Get Help](#how-to-get-help)
- [Contributing](#contributing)
- [References](#references)
- [Further Reading](#further-reading)
- [License](#license)
- [Authors](#authors)

## About the Project

This repository contains reusable **General Purpose Input/Output (GPIO) drivers** and example firmware for the **FRDM-MCXC444**. The drivers are written in **bare-metal C** and use configuration tables to keep peripheral setup separate from application logic. The button/LED applications provide simple hardware bring-up examples for the reusable drivers.

The project follows layered driver, hardware-abstraction, and application design principles to provide a structured and configurable foundation for reusable embedded firmware. MISRA-C guidance is included as a reference for safety and reliability; formal MISRA-C compliance has not been verified.

**[Back to top](#table-of-contents)**

## Peripheral Drivers

### GPIO

The GPIO driver initializes pins from an application-provided configuration table. It supports GPIO input/output mode, pull-up and pull-down resistors, slew-rate configuration, and pin read, write, and toggle operations. Direct register read/write helpers are also available.

### Key Features

- Table-driven GPIO initialization through `GPIO_init`.
- GPIO input and output configuration, including pull-up, pull-down, and no-resistor modes.
- Pin read, write, and toggle operations.
- Direct register access through `GPIO_registerWrite` and `GPIO_registerRead`.
- Table-driven GPIO interrupt setup and callback dispatch.
- Separate polling and interrupt-driven example applications.
- Assertions in the GPIO driver to check configuration and pin-operation inputs.

The GPIO driver and application configuration are in `Firmware-Code/MCX-Reusable-Drivers/drivers/` and `Firmware-Code/MCX-Reusable-Drivers/source/button-led/`, respectively.

### GPIO interrupts

The GPIO IRQ driver configures pin interrupts from a table containing the port, pin, IRQC trigger, and callback. It clears pending pin flags and dispatches callbacks from the available PORT handlers. On the MCXC444, PORTC and PORTD share an interrupt vector; callbacks run in interrupt context and should remain short and non-blocking.

The interrupt driver and application configuration are in `Firmware-Code/MCX-Reusable-Drivers/drivers/` and `Firmware-Code/MCX-Reusable-Drivers/source/button-led-exti/`, respectively.

### Technical Details

- **Microcontroller:** NXP MCXC444, Arm Cortex-M0+.
- **Board:** FRDM-MCXC444.
- **Language:** Embedded C (bare-metal).
- **IDE/debugging:** VS Code with MCUXpresso debug support, or MCUXpresso tools.
- **Toolchain:** Arm GNU Toolchain (`arm-none-eabi-gcc`).
- **Build system:** CMake and Ninja.
- **Documentation:** Doxygen-style comments are used in the driver source; generated API documentation is planned.

**[Back to top](#table-of-contents)**

## Example applications

| CMake target | Application | Behavior |
| --- | --- | --- |
| `MCX-Reusable-Drivers` | `source/button-led/` | GPIO polling example |
| `button-led-exti` | `source/button-led-exti/` | SW2 on PTC3 uses a falling-edge interrupt; the callback posts an event flag and the main loop toggles the RGB LED |

## Project Status

![Application Status](https://img.shields.io/badge/applications-validated-brightgreen)

- **Current version:** v0.1
- **Target board:** FRDM-MCXC444

- GPIO configuration table and pin operations are implemented.
- GPIO pin interrupt configuration and PORT callback dispatch are implemented.
- Unit tests are not currently included.
- Both the polling and interrupt-driven applications have been validated and work as expected.

**[Back to top](#table-of-contents)**

## Getting Started

### Getting the Source

Clone the repository and enter the CMake project directory:

```bash
git clone https://github.com/JoseLuis-Figueroa/mcx-reusable-drivers.git
cd mcx-reusable-drivers/Firmware-Code/MCX-Reusable-Drivers
```

**[Back to top](#table-of-contents)**

## Requirements

### Dependencies

- Visual Studio Code.
- CMake Tools extension for CMake presets, configuration, and builds.
- MCUXpresso extension for VS Code.
- MCUXpresso SDK for the FRDM-MCXC444.
- Arm GNU Toolchain (`arm-none-eabi-gcc`).
- CMake and Ninja.
- Doxygen (optional, for generating API documentation).

## Build

### Build an application

- Open the `MCX-Reusable-Drivers` folder in VS Code.
- Open the Command Palette with **Ctrl+Shift+P**.
- Run **CMake: Clean** if you want to remove previous build outputs. This step is optional.
- Run **CMake: Set Build Target**.
- Select `MCX-Reusable-Drivers` or `button-led-exti`.
- Run **CMake: Build Target**. The build output appears in the `Debug` folder.

**[Back to top](#table-of-contents)**

## Debug

### Debug that application

- Connect the FRDM-MCXC444 board and its debug probe.
- Build the matching target using the steps above.
- Open Run and Debug with **Ctrl+Shift+D**.
- Select the matching launch profile: **Debug button-led** for `MCX-Reusable-Drivers`, or **Debug button-led-exti** for `button-led-exti`.
- Set breakpoints in the selected application's `main.c`, then press **F5** to start debugging.

**[Back to top](#table-of-contents)**

## Running Tests

Both application targets have been validated and worked as expected on the FRDM-MCXC444. To repeat the board-level check, flash and debug the corresponding application.

**[Back to top](#table-of-contents)**

## Usage

The repository includes two button/LED applications:

- **GPIO polling (`MCX-Reusable-Drivers`):** PTB16 is configured as an input/header pin. The main loop reads its state, updates the RGB LED outputs, and demonstrates pin toggling and direct register access through `GPIO_registerWrite` and `GPIO_registerRead`. The loop has no delay.
- **GPIO interrupt (`button-led-exti`):** SW2 on PTC3 is configured as an active-low input with a pull-up. Pressing SW2 produces a falling-edge interrupt; the callback sets an event flag, and the main loop responds by toggling the RGB LED.

An earlier hardware demonstration of the GPIO driver is available below:

<p align="center">
    <img src="Documentation/Doxygen/Images/NXP-MCUX.gif" alt="GPIO hardware demonstration">
</p>

<p align="center">GPIO hardware demonstration.</p>

**[Back to top](#table-of-contents)**

## Release Process

New features and updates are published under versioned tags.

### Versioning

The project uses [Semantic Versioning](https://semver.org/). The latest documented version is **v0.1**.

### Release Contents

- `v0.0`: Initial GPIO reusable driver release.
- `v0.1`: The GPIO interrupt driver release.

**[Back to top](#table-of-contents)**

## How to Get Help

Create an [issue in this repository](https://github.com/JoseLuis-Figueroa/mcx-reusable-drivers/issues) or contact the author through the GitHub profile.

**[Back to top](#table-of-contents)**

## Contributing

Pull requests are welcome. See [CONTRIBUTING.md](Documentation/CONTRIBUTING.md) for the development process and contribution guidance.

**[Back to top](#table-of-contents)**

## References

- [NXP MCX C44x product information](https://www.nxp.com/products/MCX-C14x-24x-44x)
- [MCUXpresso IDE](https://www.nxp.com/design/design-center/software/development-software/mcuxpresso-software-and-tools-/mcuxpresso-integrated-development-environment-ide:MCUXpresso-IDE)
- [Arm GNU Toolchain downloads](https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads)
- [MISRA-C](https://www.misra.org.uk/)
- [Reusable Firmware Development](https://www.beningo.com/store/developing-reusable-firmware-a-practical-approach-to-apis-hals-and-drivers/) by Jacob Beningo

## Further Reading

The references above include the NXP MCX C44x product information, MISRA-C guidance, and reusable firmware development material.

**[Back to top](#table-of-contents)**

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE).

**[Back to top](#table-of-contents)**

## Authors

[Jose Luis Figueroa](https://github.com/JoseLuis-Figueroa)

