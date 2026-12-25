# ESP32 Micro-Drone and ESP-NOW Transmitter

A brushed-motor micro quadcopter with a 3D-printed frame, hand-soldered motor drivers and a handheld transmitter, both built around the ESP32.

![Micro-drone and handheld transmitter](esp32-micro-drone/Media/photo.jpg)

**[▶ Watch the video](esp32-micro-drone/Media/video.mp4)** · **[View the 3D frame](esp32-micro-drone/CAD_files/DroneFrame.stl)**

## What I built
- Designed the drone frame in Onshape and printed it in PETG
- Built the MOSFET motor drivers on perfboard, including 0603 SMD parts
- Built the handheld transmitter on perfboard
- Wrote the transmitter code on top of the espnow-rclink library, with help from Microsoft Copilot
- Used the open-source esp-fc firmware as the flight controller

## How it works
```
Joysticks, switches, knobs
        ↓
Transmitter (ESP32)
        ↓  ESP-NOW, 8 channels, 50 Hz
Drone (ESP32 running esp-fc)  ←  MPU6050 gyro/accelerometer
        ↓  PWM
AO3400 MOSFET drivers
        ↓
4 brushed motors
```

## Motor driver
Each motor is switched by an AO3400 N-channel MOSFET:

| Part | Purpose |
|---|---|
| 100 Ω resistor, GPIO to gate | Limits the current surge when the gate switches |
| 10 kΩ resistor, gate to ground | Keeps the motor off while the ESP32 is booting or the pin is floating |
| Flyback diode across the motor | Absorbs the voltage spike when the motor is switched off |

## Transmitter features
- Stick centres (roll, pitch, yaw) calibrated automatically at power-on
- Low-pass filter to smooth joystick readings
- 5% deadzone around stick centre
- Software debounce on both switches

| Channel | Function | Input | ESP32 pin |
|---|---|---|---|
| 1 | Roll | Right stick | GPIO 35 |
| 2 | Pitch | Right stick | GPIO 34 |
| 3 | Throttle | Left stick | GPIO 33 |
| 4 | Yaw | Left stick | GPIO 32 |
| 5 | AUX 1 | Toggle switch 1 | GPIO 26 |
| 6 | AUX 2 | Toggle switch 2 | GPIO 25 |
| 7 | AUX 3 | Potentiometer 1 | GPIO 36 |
| 8 | AUX 4 | Potentiometer 2 | GPIO 39 |

## Components
| Drone | Transmitter |
|---|---|
| ESP32 WROOM-32 DevKit V1 | ESP32 WROOM-32 DevKit V1 |
| 4 × 720 coreless brushed motors | 2 × joystick modules |
| 4 × 55 mm propellers | 2 × toggle switches |
| MPU6050 | 2 × potentiometers |
| 4 × AO3400 drivers on perfboard | Perfboard |
| 1S 600 mAh LiPo, XT30 connector | 2S Li-ion |
| 5 V boost converter module | Mini360 buck converter (5 V) |

## Repository layout
- [`Code/Flight_Controller`](esp32-micro-drone/Code/Flight_Controller) – esp-fc firmware
- [`Code/Transmitter`](esp32-micro-drone/Code/Transmitter) – transmitter code (PlatformIO)
- [`CAD_files`](esp32-micro-drone/CAD_files) – frame in STL and 3MF
- [`Media`](esp32-micro-drone/Media) – photo and video

## Next steps
- Draw the circuit schematics in KiCad

## Credits
- Flight controller firmware: [rtlopez/esp-fc](https://github.com/rtlopez/esp-fc)
- ESP-NOW link library: [rtlopez/espnow-rclink](https://github.com/rtlopez/espnow-rclink)

---
Built by **Sohail**
