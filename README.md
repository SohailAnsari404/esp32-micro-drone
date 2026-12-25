# 🚁 Custom ESP32 Micro-Drone & ESP-NOW Transmitter

A fully custom-built micro-drone featuring a hand-soldered Electronic Speed Controller (ESC), a 3D-printed frame, and a custom handheld transmitter using low-latency ESP-NOW communication.

## 📸 Project Showcase
*(Note: Drag and drop 1-2 photos of your drone, transmitter, or perfboard circuits here later!)*

## ⚙️ Hardware Specifications
### Flight Controller & Drone
- **MCU:** ESP32 WROOM-32 DevKit V1
- **Motors & Props:** 720 Coreless Brushed Motors (7mm x 20mm) with 55mm propellers
- **Sensors:** MPU6050 (6-Axis Gyroscope/Accelerometer)
- **Power:** 1S 600mAh LiPo battery with XT30 connector
- **Custom ESC:** Hand-soldered perfboard circuit using AO3400 MOSFETs, flyback diodes, 100Ω gate resistors, and 10KΩ gate-to-ground pulldown resistors for reliable switching.
- **Voltage Regulation:** Custom 5V boost converter circuit for MCU and sensor power.

### Custom Transmitter
- **MCU:** ESP32 WROOM-32 DevKit V1
- **Controls:** 2x Analog Joystick Modules, 2x Toggle Switches, 2x Potentiometers
- **Power:** 2S Li-Ion cell stepped down to 5V using a Mini360 buck converter
- **Charging:** TP4056 charging module for safe battery management

## 📡 Wireless Communication
- **Protocol:** ESP-NOW (Peer-to-peer, connectionless Wi-Fi protocol for ultra-low latency)
- **Firmware Sources:** 
  - Flight Controller: Adapted from [rtlopez/esp-fc](https://github.com/rtlopez/esp-fc)
  - Transmitter: Adapted from [rtlopez/espnow-rclink](https://github.com/rtlopez/espnow-rclink)

## 🛠️ Tools & Technologies Used
- **Firmware:** C/C++, Arduino IDE, Microsoft Copilot (for code adaptation and library integration)
- **Mechanical Design:** Onshape CAD (Custom frame design)
- **Prototyping:** Perfboard, SMD & Through-hole Soldering
- **Manufacturing:** 3D Printing (PETG filament on Bambu Lab A1 Mini)
- **Future Work:** Migrating perfboard designs to formal KiCad schematics for better documentation.

## 🚀 How It Works
1. The transmitter reads analog inputs from joysticks and potentiometers, alongside digital states from toggle switches.
2. Data is packaged and broadcast via ESP-NOW to the drone's ESP32.
3. The flight controller processes the input alongside real-time MPU6050 IMU data.
4. PWM signals are sent to the custom AO3400 MOSFET ESC to adjust motor speeds and maintain stable flight.

## 📚 Lessons Learned
- Gained deep practical experience reading MOSFET datasheets to design a functional, compact ESC from scratch, including proper gate drive resistor selection.
- Learned the importance of clean power delivery and signal integrity when prototyping high-current circuits on perfboard.
- Successfully debugged and integrated open-source Betaflight-style firmware for a non-standard microcontroller using AI-assisted development workflows.

---
*Built by Sohail | [Link to your LinkedIn]*
