<div align="center">

# 🚗 Automated Access Control and Signaling System

**Automatic parking gate with Arduino UNO**

[🇧🇷 Português](README.md) | 🇺🇸 English

![Arduino](https://img.shields.io/badge/Arduino-UNO-00979D?logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/language-C%2B%2B-00599C?logo=cplusplus&logoColor=white)
![Tinkercad](https://img.shields.io/badge/schematic-Tinkercad-F15A24)
![Status](https://img.shields.io/badge/status-completed-success)
![License](https://img.shields.io/badge/license-MIT-blue)

<img src="docs/fotos/01-visao-geral.jpg" alt="Prototype overview" width="600">

</div>

---

## 📑 Table of contents

- [About](#-about)
- [Team](#-team)
- [Features](#-features)
- [Components](#-components)
- [Block diagram](#-block-diagram)
- [Wiring diagram](#-wiring-diagram)
- [Pinout](#-pinout)
- [How it works](#-how-it-works)
- [Logic flowchart](#-logic-flowchart)
- [Getting started](#-getting-started)
- [Tests and results](#-tests-and-results)
- [Photo log](#-photo-log)
- [Challenges and solutions](#-challenges-and-solutions)
- [Future improvements](#-future-improvements)
- [Repository structure](#-repository-structure)
- [License](#-license)

---

## 📌 About

A company that runs a parking lot needs to control vehicle entry **without relying on a person** to open and close the gate for every arrival. This project solves that: the system **automatically detects** an approaching vehicle, **opens the way** and **informs the driver**, through light and sound signals, about the current access state.

The prototype was built at reduced scale with an **Arduino UNO**, integrating sensors, an adjustment element and actuators into a single control system.

| | |
|---|---|
| **Institution** | Faculdade Engenheiro Salvador Arena (FESA), Brazil |
| **Program** | B.Sc. in Computer Engineering |
| **Course** | Applied Electricity (Eletricidade Aplicada) |
| **Term** | 2nd semester |
| **Presentation date** | Nov 13, 2026 — São Bernardo do Campo |

---

## 👥 Team

| Name |
|---|
| Gustavo Ferreira Prudêncio Leal |
| Eric Macedo Carvalho |
| Wictor Carlos |
| Rian |
| João |
| Eduardo |

---

## ✨ Features

- 📡 **Approach detection** with an HC-SR04 ultrasonic sensor; distances printed to the Serial Monitor.
- 🎛️ **Adjustable detection distance** from **10 cm to 50 cm** via potentiometer, no code changes needed.
- 🚧 **SG90 servo gate**: closed at 0°, opens to 90° with **smooth motion** (1° every 25 ms).
- ⏱️ **Timed closing**: waits **7 seconds** after the vehicle leaves.
- 🛡️ **Anti-crush safety**: the gate **won't close** while a vehicle is detected.
- 🔘 **Manual opening** via push button, protected against repeated triggering.
- 🚦 **Light signaling** with an RGB LED (blue / green / red).
- 🔊 **Sound signaling** with a passive buzzer: beeps **speed up** as closing approaches.

---

## 🧰 Components

| Qty | Component | Notes |
|:---:|---|---|
| 1 | Arduino UNO | Powered via USB |
| 1 | HC-SR04 ultrasonic sensor | Distance measurement |
| 1 | SG90 servo motor | Represents the gate (~180° travel) |
| 1 | RGB LED | **Common cathode** |
| 3 | 1 kΩ resistors | Current limiting for RGB channels |
| 1 | Passive buzzer | Sound signal |
| 1 | Push button | Manual opening (internal pull-up) |
| 1 | Potentiometer | Detection distance adjustment |
| 1 | Breadboard | Assembly |
| — | Jumper wires | Connections |
| 1 | USB cable | Power and programming |

---

## 🧩 Block diagram

```mermaid
flowchart LR
    subgraph IN[Inputs]
        S[HC-SR04 ultrasonic sensor<br/>distance]
        P[Potentiometer<br/>detection distance]
        B[Push button<br/>manual opening]
    end
    subgraph CPU[Processing]
        A[Arduino UNO<br/>Input reading<br/>Automatic & manual logic<br/>Timing]
    end
    subgraph OUT[Outputs]
        M[SG90 servo<br/>gate]
        L[RGB LED<br/>system state]
        Z[Passive buzzer<br/>sound signal]
    end
    S --> A
    P --> A
    B --> A
    A --> M
    A --> L
    A --> Z
```

<details>
<summary>Original diagram (Portuguese)</summary>
<div align="center"><img src="docs/diagramas/diagrama-blocos.png" width="700"></div>
</details>

---

## ⚡ Wiring diagram

<div align="center">
<img src="docs/diagramas/diagrama-eletrico.jpg" alt="Wiring diagram" width="750">
</div>

Schematic made in **Tinkercad**, matching the team's actual build: 5 V supply, common GND, RGB LED resistors and every pin labeled.

---

## 📍 Pinout

| Component | Terminal | Arduino pin | Function |
|---|---|:---:|---|
| HC-SR04 | TRIG | **D2** | Sends the pulse that triggers a measurement |
| HC-SR04 | ECHO | **D4** | Returns the pulse whose length gives the distance |
| SG90 servo | Signal | **D3** | Gate position command (0° and 90°) |
| Passive buzzer | Signal | **D8** | Opening and closing sound signals |
| Push button | Signal | **D7** | Manual opening request |
| Potentiometer | Wiper (middle) | **A0** | Detection distance adjustment (10–50 cm) |
| RGB LED | Red (R) | **D9** | Gate closed |
| RGB LED | Green (G) | **D10** | Gate open |
| RGB LED | Blue (B) | **D11** | Idle, no object detected |

> **1 kΩ** resistor on each RGB LED channel (**common cathode**). Module VCC at **5 V** and all grounds tied together.

---

## ⚙️ How it works

### 1. Approach detection
The Arduino sends a **10 µs** pulse to TRIG. The HC-SR04 emits an ultrasonic burst and holds ECHO high for the sound's round-trip time. Distance is computed as:

```
distance (cm) = time (µs) × 0.0343 / 2   ≈   time / 58.2
```

If no echo arrives within 30 ms, the reading is discarded (`-1`). Readings below 2 cm are also treated as invalid. When the distance is **≤ the configured limit**, the system considers a vehicle present.

### 2. Potentiometer influence
The analog reading on A0 (0 to 1023) is linearly mapped to **10–50 cm** with `map()`. The pot is re-read **on every measurement**, so the limit can be changed while the system runs, even with the gate open.

### 3. Opening and closing
- Normally the gate stays **closed at 0°**.
- When a vehicle is detected, the servo turns **slowly to 90°** (1° per 25 ms ≈ 2.25 s).
- The gate stays open for **at least 7 seconds** and only closes after **one full second with no vehicle detected**.
- Closing is also **slow**, to avoid accidents.

### 4. Manual operation
- Pressing the button opens the gate immediately, regardless of the sensor.
- The program reacts only to the **released → pressed transition** and waits while the button is held, preventing repeated triggers (logical debounce).
- **Return to automatic:** on release, the gate closes if no vehicle is present; otherwise the automatic mode takes over and keeps it open.

### 5. Light and sound signaling

| State | RGB LED | Buzzer |
|---|:---:|---|
| Idle, no vehicle | 🔵 Blue | Silent |
| Gate open | 🟢 Green | 262 Hz beeps (C note) |
| Countdown to close | 🟢 Green | Beeps **speeding up**: 1, 2, 3… up to 7 per second |
| Gate closing / closed | 🔴 Red | Silent (red held for 1 s) |

The color change happens **in the same code block** that drives the servo, so the LED always matches the gate's real state. The accelerating beeps let the driver know the gate is about to close **without looking at it**.

---

## 🔁 Logic flowchart

```mermaid
flowchart TD
    A([Loop start]) --> B[LED blue - idle]
    B --> C{Button pressed?}
    C -- Yes --> D[Open gate to 90°<br/>LED green]
    D --> E[Wait for button release]
    E --> F{Vehicle present?}
    F -- No --> G[Close gate<br/>LED blue]
    F -- Yes --> H
    G --> H{Vehicle within<br/>limit?}
    C -- No --> H
    H -- No --> I[Serial: no vehicle]
    H -- Yes --> J[Serial: distance<br/>LED green<br/>Open gate to 90°]
    J --> K[Second s: play s+1 beeps<br/>max 7, read sensor]
    K --> L{s ≥ 7 AND second clear<br/>AND button released?}
    L -- No --> K
    L -- Yes --> M[LED red<br/>Close gate slowly<br/>Wait 1 s]
    I --> N[Wait 100 ms]
    M --> N
    N --> A
```

---

## 🚀 Getting started

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Clone the repository:
   ```bash
   git clone https://github.com/YOUR-USERNAME/controle-acesso-arduino.git
   ```
3. Build the circuit following the [wiring diagram](#-wiring-diagram) and [pinout](#-pinout).
4. Open `firmware/controle_acesso/controle_acesso.ino` in the Arduino IDE.
5. Select **Tools → Board → Arduino UNO** and the right port.
6. Click **Upload**.
7. Open the **Serial Monitor** at **9600 baud** to follow the readings.

> The `Servo.h` library ships with the Arduino IDE.

**Sample Serial Monitor output** (messages are in Portuguese):
```
Sensor ultrassônico iniciado                          -> Ultrasonic sensor started
Nenhum veículo detectado no limite definido de 30 cm  -> No vehicle within the 30 cm limit
Veículo detectado! Abrindo cancela...                 -> Vehicle detected! Opening gate...
Distância medida: 12.45 cm                            -> Measured distance: 12.45 cm
ACIONAMENTO MANUAL DETECTADO! ABRINDO CANCELA         -> MANUAL TRIGGER! OPENING GATE
```

---

## 🧪 Tests and results

| # | Condition | Expected | Obtained |
|:---:|---|---|---|
| 1 | Object outside the set distance | Gate closed | ✅ Gate closed |
| 2 | Object inside the set distance | Gate open | ✅ Gate open |
| 3 | Potentiometer changed | Detection distance changes | ✅ Detection distance changed |
| 4 | Button pressed | Manual opening | ✅ Manual opening |
| 5 | Object leaves | Closes after set time | ✅ Closed after set time with no vehicle detected |
| 6 | State change | Matching light and sound signals | ✅ Matching signals |

Beyond the requirements, the team added a feature that **prevents the gate from closing while a vehicle is detected**.

---

## 📸 Photo log

| | |
|:---:|:---:|
| <img src="docs/fotos/01-visao-geral.jpg" width="380"><br>**Figure 3** – Prototype overview | <img src="docs/fotos/02-protoboard.jpg" width="380"><br>**Figure 4** – Breadboard assembly |
| <img src="docs/fotos/03-sensor-servo.jpg" width="380"><br>**Figure 5** – HC-SR04 and SG90 connections | <img src="docs/fotos/04-sinalizacao.jpg" width="380"><br>**Figure 6** – Signaling circuit (RGB LED and buzzer) |
| <img src="docs/fotos/05-cancela-fechada.jpg" width="380"><br>**Figure 7** – Prototype with the gate closed | <img src="docs/fotos/06-cancela-aberta.jpg" width="380"><br>**Figure 8** – Prototype with the gate open |

---

## 🛠️ Challenges and solutions

| Challenge | Solution |
|---|---|
| Gate could close on a vehicle still passing | 7 s minimum countdown and closing only after **one full second without detection** |
| Holding the button caused repeated triggers | Loop waits for the button to be released before continuing |
| Abrupt servo motion | `moveCancela()` moves 1° every 25 ms |
| False sensor readings (no echo or < 2 cm) | 30 ms timeout on `pulseIn()` and invalid readings discarded |
| Adjusting the limit while the gate is open | Pot re-read on every measurement inside `temVeiculo()` |
| SG90 current may destabilize the board | Observed during tests; separate supply suggested as an improvement |

---

## 🔮 Future improvements

- **Separate power supply** for the servo to avoid voltage drops on the Arduino.
- **Average several sensor readings** before opening, reducing false detections.
- **LCD/OLED display** showing the set distance and system state.
- Replace `delay()` with `millis()` for **non-blocking** logic.

---

## 📂 Repository structure

```
controle-acesso-arduino/
├── README.md                    # Documentação em português
├── README.en.md                 # Documentation in English
├── LICENSE
├── firmware/
│   └── controle_acesso/
│       └── controle_acesso.ino  # Full, commented source code
└── docs/
    ├── diagramas/               # Block and wiring diagrams
    ├── fotos/                   # Assembly photos
    └── relatorio/               # Technical report (PT-BR, .docx)
```

> Identifiers in the code (`cancela` = gate, `temVeiculo` = hasVehicle, `moveCancela` = moveGate, `medeDistancia` = measureDistance, `limite` = limit) are in Portuguese; every comment is bilingual.

---

## 📄 License

Distributed under the **MIT** license. See [LICENSE](LICENSE).

<div align="center">

Made by Computer Engineering students at **FESA** — 2026

</div>
