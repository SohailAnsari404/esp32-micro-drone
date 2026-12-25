# 📂 Flight Controller & Transmitter Code

This folder contains the firmware for both the drone and the handheld transmitter.

## 📁 Folder Structure
- `flight_controller/` - Contains the adapted esp-fc firmware for the ESP32 WROOM-32.
- `transmitter/` - Contains the custom ESP-NOW transmitter code adapted from espnow-rclink.

## ⚙️ Dependencies & Libraries
- Arduino IDE / PlatformIO
- ESP32 Board Package
- MPU6050 Library (for IMU data)
- ESP-NOW Library (built into ESP32 core)

## 📝 Credits & Original Sources
This code is heavily adapted and modified from the following open-source projects:
- **Flight Controller Base:** [rtlopez/esp-fc](https://github.com/rtlopez/esp-fc)
- **Transmitter Base:** [rtlopez/espnow-rclink](https://github.com/rtlopez/espnow-rclink)

*Modifications were made to integrate custom ESC pin mappings, MPU6050 calibration, and Microsoft Copilot was used to assist in adapting the ESP-NOW communication library for the custom transmitter hardware.*
