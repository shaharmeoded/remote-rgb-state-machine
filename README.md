# IR-Controlled RGB LED State Machine

An embedded C++ project built on the **Arduino Mega 2560** using **PlatformIO**. This system implements a state-based infrared (IR) controller that manages the power state and per-channel PWM brightness of an RGB LED via an NEC-protocol IR remote.

<img width="1000" height="750" alt="df52b998-0d3e-4c80-8fc3-481d5caaf70b" src="https://github.com/user-attachments/assets/56fe6e84-cd85-43b7-ba93-457b6390af76" />

## Features
* **State-Gated Input:** All color selection and brightness commands are locked when the system is powered off (`onValue == false`), responding only to the Power toggle button.
* **Per-Channel PWM Dimming:** Independent 5-step brightness control (0–255 in increments of 51) for Red, Green, and Blue channels.
* **State Persistence:** Turning the system off cuts power to the RGB LED and status indicator while retaining the configured color levels in memory for the next power-on cycle.
* **Repeat-Signal Filtering:** Filters out NEC repeat frames (`IRDATA_FLAGS_IS_REPEAT`) to prevent unintended double-toggles or erratic brightness jumps.

## Hardware & Pinout
* **Microcontroller:** Arduino Mega 2560 (ATmega2560)
* **Components:** IR Receiver Module (VS1838B / TSOP4838), Common-Cathode RGB LED, Status LED, 220Ω current-limiting resistors.

| Component | Arduino Mega Pin | Mode / Signal |
| :--- | :--- | :--- |
| **IR Receiver (Signal)** | `D11` | Digital Input (NEC Protocol) |
| **Blue Channel (RGB)** | `D4` | PWM Output (`analogWrite`) |
| **Green Channel (RGB)** | `D5` | PWM Output (`analogWrite`) |
| **Red Channel (RGB)** | `D6` | PWM Output (`analogWrite`) |
| **Power Status LED** | `D8` | Digital Output |

## Remote Control Mapping (NEC Protocol)

| Remote Button | Hex Command | Action |
| :--- | :--- | :--- |
| **POWER** | `0x45` | Toggle system power state (locks/unlocks other controls) |
| **1** | `0x0C` | Select **Blue** channel |
| **2** | `0x18` | Select **Green** channel |
| **3** | `0x5E` | Select **Red** channel |
| **VOL+** | `0x46` | Increase selected channel brightness (+20% / +51 PWM) |
| **VOL-** | `0x15` | Decrease selected channel brightness (-20% / -51 PWM) |

## Getting Started

### Prerequisites
* [Visual Studio Code](https://code.visualstudio.com/) with the [PlatformIO IDE](https://platformio.org/) extension.
* `IRremote` library (automatically managed via `platformio.ini`).

### Build & Upload
1. Clone this repository: `git clone https://github.com/shaharmeoded/remote-rgb-state-machine.git`
2. Open the project folder in VS Code.
3. Connect the Arduino Mega 2560 via USB and click **PlatformIO: Upload** (`→`) in the bottom toolbar.
4. Open the **Serial Monitor** (`9600 baud`) to view real-time state changes and channel intensity logs.
