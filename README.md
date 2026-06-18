# Smart Automated Irrigation System 🌱

An automated soil moisture monitoring and irrigation control system built using an **ESP32**, **PlatformIO**, and the **Arduino framework**.

The system uses a **Finite State Machine (FSM)** for safe pump control, an **Exponential Moving Average (EMA)** filter for sensor noise reduction, and a **non-blocking timing architecture** using `millis()` for responsive operation.

---

## 🚀 Features

### Non-Blocking Firmware Design
- Uses `millis()` timing instead of `delay()`
- Keeps the system responsive while monitoring sensors and controlling outputs

### Noise Filtering

Raw ADC values from sensors can fluctuate due to electrical noise.  
This project applies an **Exponential Moving Average (EMA) low-pass filter** to stabilize readings.

Formula:

```text
Filtered = (α × Current Reading) + ((1 - α) × Previous Filtered Value)
```

Filter coefficient:

```text
α = 0.1
```

### Hysteresis-Based Pump Control

Hysteresis prevents rapid relay switching by using separate ON and OFF thresholds.

| Condition | Action |
|---|---|
| Moisture < 30% | Start Pump |
| Moisture > 70% | Stop Pump |

### Finite State Machine Control

The irrigation logic is controlled using a state machine:

```
WET
 |
 ↓
PUMP_STARTS
 |
 ↓
PUMP_RUNNING
```

This ensures predictable pump operation and avoids unstable transitions.

### Wokwi Simulation Support

The project is configured for simulation using the VS Code Wokwi extension.

---

# 🛠 Hardware Simulation Setup

The virtual circuit is created using Wokwi.

## Components Used

| Component | Purpose |
|---|---|
| ESP32 DevKitC V4 | Main controller |
| Slide Potentiometer | Simulates soil moisture sensor |
| Relay Module | Simulates water pump switching |

---

## 🔌 Pin Configuration

| Component | Pin | ESP32 GPIO |
|---|---|---|
| Soil Moisture Sensor Signal | Analog Output | GPIO 34 |
| Relay Input | Digital Control | GPIO 23 |
| Sensor VCC | Power | 3.3V |
| Sensor GND | Ground | GND |
| Relay VCC | Power | VIN / 5V |
| Relay GND | Ground | GND |

---

# 📐 Signal Processing Pipeline

```
Raw ADC Reading
        |
        ↓
ADC Constraint Range
        |
        ↓
EMA Low Pass Filter
        |
        ↓
Moisture Percentage Conversion
        |
        ↓
FSM Decision Logic
        |
        ↓
Relay Control
```

---

## ADC Conversion

The sensor value is limited between calibrated dry and wet values:

```
Dry Value  = 1200
Wet Value  = 3200
```

The value is then mapped to:

```
0%   → Completely Dry
100% → Fully Wet
```

---

# 📂 Project Structure

```
Smart-Automated-Irrigation-System
│
├── src
│   └── main.cpp
│
├── diagram.json
│
├── platformio.ini
│
└── wokwi.toml
```

---

# ⚙️ Installation & Running

## Requirements

Install:

- VS Code
- PlatformIO IDE Extension
- Wokwi Simulator Extension

---

## Clone Repository

```bash
git clone https://github.com/YOUR_USERNAME/smart-automated-irrigation-system.git
```

Move into the project folder:

```bash
cd smart-automated-irrigation-system
```

Open the folder in VS Code.

---

## Build Firmware

Using PlatformIO:

```
PlatformIO → Build
```

or terminal:

```bash
pio run
```

---

## Run Simulation

1. Open VS Code Command Palette

```
Ctrl + Shift + P
```

2. Select:

```
Wokwi: Start Simulator
```

The ESP32 firmware will run inside the virtual circuit.

---

# 🧰 Technologies Used

- ESP32
- Arduino Framework
- PlatformIO
- C++
- Wokwi Simulator
- ADC Signal Processing
- Digital Filtering
- Finite State Machines

---

# 📌 Future Improvements

- Add real capacitive soil moisture sensor
- Add OLED display
- Add Wi-Fi monitoring dashboard
- Add weather-based irrigation decisions
- Store moisture history using SD card / SPIFFS

