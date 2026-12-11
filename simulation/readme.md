
# Alcohol Sensing and Engine Locking System

An embedded safety system built around the **AT89C52 (8051)** microcontroller and **MQ-3** alcohol sensor to prevent impaired driving. When alcohol vapor is detected above the threshold, the system triggers a visual warning on a **16×2 LCD**, illuminates a red alert LED, and cuts power to the vehicle ignition motor via an **L293D** motor driver.

---

## Repository Structure

```text
├── Alcohol Sensing and Engine Locking System.pdsprj   # Proteus schematic & simulation file
└── readme.md                                          # Project documentation & pinout
```

---

## System Architecture

```mermaid
flowchart LR
    MQ3["MQ-3 Alcohol Sensor<br/>(GAS1)"] -->|OUT → P1.0| MCU["AT89C52<br/>Microcontroller (U1)"]
    MCU -->|P2.0–P2.2, P3.0–P3.7| LCD["16x2 LCD<br/>(LM016L)"]
    MCU -->|P2.3, P2.4| DRV["L293D Motor Driver<br/>(U2)"]
    DRV -->|OUT1, OUT2| MTR["DC Ignition Motor<br/>(12V)"]
    MCU -->|P2.5| GLED["Green LED (D1)<br/>Engine Unlocked"]
    MCU -->|P2.6| RLED["Red LED (D2)<br/>Alcohol Alert"]
```

---

## Hardware & Simulation Components

| Designator | Component | Value / Model | Purpose |
| :--- | :--- | :--- | :--- |
| `U1` | Microcontroller | `AT89C52` | Core 8-bit 8051 controller handling sensor polling, LCD messages, and motor interlock |
| `GAS1` | Alcohol Sensor | `MQ-3` | Detects ethanol/alcohol concentration and outputs digital/threshold signal to `P1.0` |
| `LCD1` | Alphanumeric Display | `LM016L` (16×2) | Displays system status (`SYSTEM READY...` and alcohol detection alerts) |
| `RV1` | Potentiometer | `1 kΩ` | Adjusts `VEE` contrast voltage for the 16×2 LCD |
| `U2` | Motor Driver IC | `L293D` | Dual H-bridge driver interfacing 5V MCU logic with the 12V DC engine motor |
| `D1` | Indicator LED | `LED-GREEN` | Indicates safe condition (no alcohol detected; engine unlocked) |
| `D2` | Indicator LED | `LED-RED` | Indicates alcohol detection warning (engine locked) |
| `X1`, `C1`, `C2` | Crystal & Capacitors | `CRYSTAL`, `33 pF` (×2) | External clock oscillator circuit for `AT89C52` |
| `C3`, `R3` | Reset Network | `10 µF`, `10 kΩ` | Active-high power-on reset circuit on pin `RST` |
| `R1`, `R2` | Simulation Test Network | `100 Ω`, `10 kΩ` | Push-button test circuit on `MQ-3` `TestPin` to simulate alcohol detection in Proteus |

---

## Microcontroller Pin Mapping (`AT89C52`)

| AT89C52 Pin | Port / Function | Connected Component | Description |
| :--- | :--- | :--- | :--- |
| Pin 1 | `P1.0 / T2` | `MQ-3` (`OUT`) | Alcohol sensor digital input (`0` = Safe, `1` = Alcohol Detected) |
| Pin 9 | `RST` | `C3` (`10 µF`) & `R3` (`10 kΩ`) | Active-high power-on reset |
| Pins 18, 19 | `XTAL2`, `XTAL1` | `X1`, `C1`, `C2` (`33 pF`) | System clock oscillator |
| Pin 21 | `P2.0 / A8` | `LCD1` Pin 4 (`RS`) | LCD Register Select (`0` = Command, `1` = Data) |
| Pin 22 | `P2.1 / A9` | `LCD1` Pin 5 (`RW`) | LCD Read/Write select (`0` = Write) |
| Pin 23 | `P2.2 / A10` | `LCD1` Pin 6 (`E`) | LCD Enable strobe |
| Pin 24 | `P2.3 / A11` | `L293D` Pin 2 (`IN1`) | Motor driver control input 1 |
| Pin 25 | `P2.4 / A12` | `L293D` Pin 7 (`IN2`) | Motor driver control input 2 |
| Pin 26 | `P2.5 / A13` | `D1` (`LED-GREEN` Anode) | Safe status indicator LED |
| Pin 27 | `P2.6 / A14` | `D2` (`LED-RED` Anode) | Alcohol alert indicator LED |
| Pins 10–17 | `P3.0`–`P3.7` | `LCD1` Pins 7–14 (`D0`–`D7`) | 8-bit parallel data bus for the 16×2 LCD |

---

## Working Principle

1. **System Initialization:**
   * On power-up, the `AT89C52` initializes the `LM016L` display in 8-bit mode and displays **`SYSTEM READY...`**.
2. **Normal Condition (No Alcohol Detected — `P1.0 = 0`):**
   * The Green LED (`D1`) turns **ON** and the Red LED (`D2`) remains **OFF**.
   * `P2.3` (`IN1`) and `P2.4` (`IN2`) energize the `L293D` H-bridge (`EN1 = VCC`, `VS = 12V`), driving the DC motor to simulate normal engine operation.
3. **Alcohol Detected (`P1.0 = 1`):**
   * Triggering the `MQ-3` sensor pulls `P1.0` **HIGH**.
   * The microcontroller turns **OFF** the Green LED (`D1`), turns **ON** the Red LED (`D2`), updates the LCD with an alcohol warning message, and sets `IN1 = IN2` on the `L293D` to immediately stop and lock the engine motor.

---

## How to Run the Simulation

1. Open **`Alcohol Sensing and Engine Locking System.pdsprj`** in **Proteus 8 Professional**.
2. Double-click **`U1` (`AT89C52`)** and load your compiled `.hex` firmware file under **Program File**.
3. Click **Play** to start the simulation and verify **`SYSTEM READY...`** appears on `LCD1`.
4. Press and hold the push button connected to **`GAS1` (`TestPin`)** to simulate alcohol detection and observe the motor lock and LED/LCD state transition.
