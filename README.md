# Alcohol Sensing and Engine Locking System (`AT89C52`)

An embedded automotive safety system built around the **AT89C52 (8051)** microcontroller and an **MQ-3** alcohol sensor to prevent impaired driving. When ethanol vapor is detected above the threshold, the system triggers an alert on a **16×2 alphanumeric LCD**, switches the status indicator from green to red, and cuts power to the ignition motor via an **L293D** H-bridge driver.

---

## Hardware Prototype Preview

| Safe Condition (Normal Operation) | Unsafe Condition (Alcohol Detected) |
| :---: | :---: |
| ![Safe Condition](hardware/Safe_condition.jpeg) | ![Unsafe Condition](hardware/Unsafe_condition.jpeg) |
| Green LED **ON**, LCD displays normal status, engine motor **RUNNING** | Red LED **ON**, LCD displays alcohol warning, engine motor **LOCKED** |

---

## Repository Structure

```text
8051-alcohol-ignition-interlock/
├── docs/
│   └── MC_PROJECT_REPORT (2).pdf                          # Complete project report & documentation
├── firmware/
│   ├── Alcohol_engine.c                                   # Embedded C source code for AT89C52
│   └── Alcohol_detection_and_engine_locking.hex           # Compiled Intel HEX binary for flashing/simulation
├── hardware/
│   ├── Circuit_Diagram_MC.pdf                             # Complete circuit schematic
│   ├── Mc_components (1).pdf                              # Bill of Materials (BOM) & component details
│   ├── Safe_condition.jpeg                                # Breadboard test: normal engine state
│   └── Unsafe_condition.jpeg                              # Breadboard test: alcohol alert & motor lock
├── simulation/
│   ├── Alcohol Sensing and Engine Locking System.pdsprj   # Proteus 8 simulation project
│   └── readme.md                                          # Simulation pinout & Proteus instructions
└── README.md                                              # Repository overview
```

---

## System Architecture

```mermaid
flowchart LR
    MQ3["MQ-3 Alcohol Sensor<br/>(GAS1)"] -->|OUT → P1.0| MCU["AT89C52<br/>Microcontroller (U1)"]
    MCU -->|P2.0–P2.2, P3.0–P3.7| LCD["16x2 LCD<br/>(LM016L)"]
    MCU -->|P2.3, P2.4| DRV["L293D Motor Driver<br/>(U2)"]
    DRV -->|OUT1, OUT2| MTR["DC Ignition Motor<br/>(12V)"]
    MCU -->|P2.5| GLED["Green LED (D1)<br/>Safe / Unlocked"]
    MCU -->|P2.6| RLED["Red LED (D2)<br/>Alert / Locked"]
```

---

## Hardware & Pinout Summary

| AT89C52 Pin | Port / Function | Connected Module | Role |
| :--- | :--- | :--- | :--- |
| Pin 1 | `P1.0 / T2` | `MQ-3` Sensor (`OUT`) | Digital alcohol threshold input (`0` = Safe, `1` = Alcohol Detected) |
| Pin 9 | `RST` | `10 µF` Capacitor & `10 kΩ` Resistor | Active-high power-on reset network |
| Pins 18, 19 | `XTAL2`, `XTAL1` | Crystal Oscillator & `33 pF` (×2) | External clock source |
| Pins 21–23 | `P2.0`–`P2.2` | `16×2 LCD` (`RS`, `RW`, `E`) | LCD control lines |
| Pins 10–17 | `P3.0`–`P3.7` | `16×2 LCD` (`D0`–`D7`) | 8-bit parallel LCD data bus |
| Pins 24, 25 | `P2.3`, `P2.4` | `L293D` (`IN1`, `IN2`) | H-bridge motor control inputs (`12V` motor supply `VS`) |
| Pin 26 | `P2.5` | Green LED (`D1`) | Safe state indicator (engine unlocked) |
| Pin 27 | `P2.6` | Red LED (`D2`) | Alcohol warning indicator (engine locked) |

> For the full schematic and component list, see [`hardware/Circuit_Diagram_MC.pdf`](hardware/Circuit_Diagram_MC.pdf) and [`hardware/Mc_components (1).pdf`](hardware/Mc_components%20(1).pdf).

---

## Getting Started

### 1. Run the Proteus Simulation
1. Open [`simulation/Alcohol Sensing and Engine Locking System.pdsprj`](simulation/Alcohol%20Sensing%20and%20Engine%20Locking%20System.pdsprj) in **Proteus 8 Professional**.
2. Double-click **`U1` (`AT89C52`)** and select [`firmware/Alcohol_detection_and_engine_locking.hex`](firmware/Alcohol_detection_and_engine_locking.hex) as the **Program File**.
3. Click **Play** to start the simulation (`SYSTEM READY...` appears on the LCD).
4. Toggle the `MQ-3` test input button to simulate alcohol vapor detection and verify the motor lockout.
5. Detailed simulation steps are documented in [`simulation/readme.md`](simulation/readme.md).

### 2. Compile Firmware from Source
1. Open [`firmware/Alcohol_engine.c`](firmware/Alcohol_engine.c) in **Keil µVision** (target device: `AT89C52`).
2. Enable **Create HEX File** under **Project → Options for Target → Output** and build the project to regenerate the `.hex` binary.

---

## Project Report & Contributors

* **Full Documentation:** [`docs/MC_PROJECT_REPORT (2).pdf`](docs/MC_PROJECT_REPORT%20(2).pdf)
* **Author:** Mohammed Safwan M  — Department of Electronics and Communication Engineering, Government Engineering College, Thrissur.
