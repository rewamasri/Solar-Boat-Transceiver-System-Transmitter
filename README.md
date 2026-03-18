# Solar Boat Transceiver System -- Transmitter

This repository contains the **transmitter firmware** for the Solar Boat Transceiver System.  
It is built using the **Arduino GIGA R1 WiFi**, the **GIGA Display Shield**, and **LVGL** for the graphical user interface.

This project provides the foundation for the receiver-side embedded software, including display initialization, UI rendering, and future integration with an NRF radio module.

---

## Hardware Requirements

- Arduino **GIGA R1 WiFi**
- Arduino **GIGA Display Shield**
- nRF24L01+PA+LNA
- NEO-6M
- BH1750
- INA219
- USB-C cable
- Computer running macOS, Windows, or Linux

---

## Software Requirements

- Arduino IDE (version 2.x recommended)
- Git (optional but recommended)

---

## 1. Install Arduino IDE

1. Go to:  
   https://www.arduino.cc/en/software
2. Download **Arduino IDE 2.x**
3. Install and launch the IDE

---

## 2. Install Arduino GIGA Board Support

1. Open **Arduino IDE**
2. Go to **Arduino IDE → Settings** (macOS)  
   or **File → Preferences** (Windows/Linux)
3. In **Additional Boards Manager URLs**, ensure the following is present:
   https://downloads.arduino.cc/packages/package_index.json
4. Click **OK**
5. Connect Arduino GIGA R1 WiFi Board to Device
6. Go to **Tools → Board → Boards Manager**
7. Search for:
   Arduino GIGA
8. Install **Arduino Mbed OS GIGA Boards**

This installs all required low-level drivers, including display support.

---

## 3. Install Required Libraries

1. Open **Library Manager** (📚 icon on the left sidebar)
2. Install the following libraries:
- **lvgl**
- **Arduino_GigaDisplayTouch**
- **RF24**
- **TinyGPSPlus**
- **Arduino_BMI270_BMM150**
- **Adafruit INA219**
- **Adafruit BusIO**
- **Adafruit GFX Library**
- **Adafruit NeoPixel**
- **Adafruit SSD1306**
- **BH1750**

> **Note:** `Arduino_H7_Video` is included automatically with the GIGA board package and does not need to be installed manually.

---

## 4. Clone or Download This Repository

### Option A: Clone with Git (recommended)

```bash
git clone https://github.com/rewamasri/Solar-Boat-Transceiver-System-Trasmitter.git
```
### Option B: Download ZIP

1. Click **Code → Download ZIP** on GitHub
2. Extract the downloaded archive to your computer

---

## 5. Open the Project in Arduino IDE

1. Launch **Arduino IDE**
2. Select **File → Open**
3. Navigate to:
   receiver/receiver.ino
4. Open the file

> Arduino requires the folder name and `.ino` file name to match exactly.

---

## 6. Select Board and Port

1. Go to **Tools → Board**
2. Select:
   Arduino GIGA R1 WiFi

3. Go to **Tools → Port**
4. Select the connected GIGA device

---

## 7. Upload and Run

1. Click **Verify (✔)** to compile
2. Click **Upload (→)** to flash the board
3. After upload completes:
   - The GIGA Display Shield should power on
   - The LVGL UI defined in the current code should appear

If the screen remains blank:
- Ensure the Display Shield is firmly seated
- Allow a few seconds after power-up for initialization

---

## 8. Current Functionality

- LVGL-based UI running on the GIGA Display Shield
- Display and touch initialization enabled
- Base structure ready for trasmitter-side telemetry and status visualization

---

## 9. GIGA ↔ NRF Radio Wiring

**TODO — PINOUT DOCUMENTATION**

| NRF Pin | GIGA Pin | Description |
|--------|----------|-------------|
| VCC | 3.3V | 3.3V power |
| GND | GND | Ground |
| CE | 7 | Chip Enable |
| CSN | 8 | Chip Select |
| MOSI | SPI MOSI | SPI MOSI |
| MISO | SPI MISO | SPI MISO |
| SCK | SPI SCK | SPI Clock |

> **Note:** Using the `YL-105 Adapter Board for NRF24L01`

> **Troubleshooting tips:**
> - Do not use in close range
> - Interfence occurs when close to walls and floors
> - Electronics interfere with radio frequency (i.e. computers, smartphones, etc)
---

## 10. Project Structure

```
Solar-Boat-Transceiver-System-Transmitter/
├── transmitter/
│ └── transmitter.ino
└── README.md
```

---

## Notes

- This repository contains **transmitter firmware only**
- Receiver firmware is maintained in a separate repository
- LVGL is used to provide a scalable, professional UI framework
- Git is used to track changes and support safe iteration

---
