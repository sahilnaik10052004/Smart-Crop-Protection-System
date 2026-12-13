# 🌾 Smart Crop Protection System

An embedded systems project designed to protect agricultural fields from wild and stray animal intrusion. Built using a **PIC16F877A microcontroller**, **PIR motion sensor**, and **GSM (SIM900A) module**, the system automatically triggers a deterrent buzzer alarm and sends real-time SMS alerts to the farmer.

## 📌 Overview

Crop damage caused by animals (such as cows, buffaloes, goats, and wild animals) leads to significant financial losses for farmers. Manual 24/7 guarding or physical barricading of large farmlands is impractical. This project provides a low-cost, automated, non-harmful intrusion detection and alert system.

### Key Features
- **Motion Detection:** Detects warm-blooded animal movement near the field using a Passive Infrared (PIR) sensor.
- **Dynamic Number Registration:** The farmer can register their phone number simply by calling the GSM module during system initialization.
- **Audio Deterrent:** Activates a loud piezo buzzer to scare animals away from the crops.
- **Real-Time SMS Alerts:** Sends an immediate `"Alert!! ANIMALS DETECTED"` SMS to the registered mobile number.
- **Live Status Display:** Displays system status, initialization progress, and alerts on a 16x2 LCD.

---

## 🛠️ Hardware Components

| Component | Specification / Role |
| :--- | :--- |
| **Microcontroller** | Microchip PIC16F877A (40-pin, 8-bit CMOS FLASH) |
| **Motion Sensor** | PIR Infrared Motion Sensor Module |
| **GSM Module** | Quad-band GSM/GPRS Module (SIM900A / SIM800) |
| **Serial Interface** | MAX232 IC (TTL to RS232 level converter) |
| **Display** | 16x2 Alphanumeric LCD (JHD162A) |
| **Alarm** | Piezo Buzzer driven via BC547 NPN Transistor |
| **Power Supply** | Bridge Rectifier + 7805 Voltage Regulator (5V DC) |

---

## 🔌 Pin Configuration (PIC16F877A)

| Peripheral | PIC16F877A Pin |
| :--- | :--- |
| **PIR Sensor Output** | `RD0` (Pin 19) |
| **Buzzer (via BC547)** | `RB0` (Pin 33) |
| **LCD RS** | `RB2` (Pin 35) |
| **LCD EN** | `RB3` (Pin 36) |
| **LCD D4 – D7** | `RB4 – RB7` (Pins 37–40) |
| **GSM Module (via MAX232)** | `RC6/TX` (Pin 25) & `RC7/RX` (Pin 26) |

---

## ⚙️ How It Works

1. **Initialization:** On power-up, the PIC16F877A initializes the 16x2 LCD and communicates with the GSM module via UART (`9600` baud) using AT commands (`ATE0`, `AT`, `AT+CMGF=1`).
2. **Farmer Registration:** The LCD displays `WAITING FOR CALL`. The farmer calls the SIM card in the GSM module; the system extracts the caller ID, hangs up (`ATH`), saves it as the admin number, and sends a confirmation SMS (`"This number is configured."`).
3. **Monitoring:** The system continuously polls the PIR sensor on `RD0`.
4. **Intrusion Alert:** When motion is detected (`PIR == 1`), the LCD displays `ALERT!!! ANIMALS DETECTED`, the buzzer activates, and an SMS alert is sent to the farmer's registered number.

---

## 📷 Diagrams & Hardware

> *(Upload your extracted images to the `assets/` folder for them to display here)*

- **Block Diagram:** `assets/block_diagram.png`
- **Circuit Diagram (Proteus 8):** `assets/circuit_diagram.png`
- **Hardware Prototype:** `assets/hardware_setup.jpg`

---

## 💻 Software & Tools Used

- **Compiler:** MikroC PRO for PIC
- **Simulation & Schematic:** Proteus 8 Professional

---

## 📄 Documentation

The complete project report (Black Book) is available in [`docs/Capstone_Project_Report.pdf`](docs/Capstone_Project_Report.pdf).

---

## 👥 Project Team

Developed as a Third Year Diploma Capstone Project in **Electronics & Telecommunication Engineering** at **Vidyalankar Polytechnic, Mumbai** (MSBTE, Academic Year 2021–2022).

- **Sahil Naik** (19201A0050)
- **Om Kasar** (19201A0023)
- **Vishvesh Manchekar** (19201A0042)

**Project Guide:** Er. Sandhya Kumar  
**Head of Department:** Er. Anjum Mujawar
