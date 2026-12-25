# Design and Development of a Custom Multirotor Drone with an ESP-NOW Transmitter

## Project Report

**Submitted in partial fulfilment of the requirements for the award of**  
[Degree / Diploma] in [Department / Programme]

**Submitted by**  
[Student name]  
[Registration / Roll number]

**Project supervisor**  
[Supervisor name and designation]

**Department of [Department name]**  
[Institution name]  
[City, Country]  
[Academic year]

> **Customization note:** Replace every square-bracketed field with verified project information. Add the institution's required declaration, certificate, acknowledgements, page numbering, and formatting. Remove any tests or features that were not performed or fitted. Do not report blank test fields as successful results.

## Abstract

This project presents the design, construction, and initial evaluation of a custom multirotor drone. The airframe was designed in computer-aided design (CAD) software and fabricated for the project. The electronic components were assembled on perforated board. Flight-control functionality is provided by the ESP-FC open-source firmware, release v0.2.1, running on an [exact controller board and microcontroller]. A separate custom transmitter was developed using the `espnow-rclink-tx` project as its base. In the documented transmitter design, an ESP32 module reads a pulse-position modulation (PPM) signal and sends eight radio-control channels over Espressif ESP-NOW; the student's exact modifications and transmitter hardware are [describe / none beyond configuration].

The flight controller uses inertial sensor measurements to estimate the aircraft's attitude, processes pilot commands, applies feedback control, and mixes the resulting commands into motor outputs for the selected frame configuration. The firmware supports configurable proportional-integral-derivative (PID) control, several sensor-fusion methods, multiple receiver and electronic speed controller protocols, and failsafe behavior. The exact sensors, motor protocol, battery, physical dimensions, and configured flight modes used in this build are listed in the implementation chapter and must be completed from the as-built drone.

The prototype was evaluated through [bench tests / restrained tests / flight tests actually completed]. Measured results for receiver response, motor-output operation, flight duration, and other selected performance criteria are reported in Chapter 5. No numerical performance result is claimed in this report until it is entered from a repeatable measurement. The project demonstrates the integration of a custom mechanical structure, hand-assembled electronics, open-source flight-control software, and a low-cost wireless control link.

**Keywords:** multirotor, drone, ESP32, ESP-FC, ESP-NOW, RC transmitter, CAD, perforated board, PID control

## Table of Contents

1. Introduction
2. Background and Related Technologies
3. System Design
4. Implementation
5. Testing and Results
6. Conclusion and Future Work
References
Appendices

## Abbreviations

| Abbreviation | Meaning |
|---|---|
| CAD | Computer-Aided Design |
| ESC | Electronic Speed Controller |
| FC | Flight Controller |
| IMU | Inertial Measurement Unit |
| PID | Proportional-Integral-Derivative |
| PPM | Pulse-Position Modulation |
| RC | Radio Control |
| SPI | Serial Peripheral Interface |
| I2C | Inter-Integrated Circuit |
| MSP | MultiWii Serial Protocol |

# 1. Introduction

## 1.1 Background

Small multirotor aircraft combine mechanical design, embedded electronics, sensors, control algorithms, radio communication, and power systems. Their ability to produce thrust through multiple independently controlled motors makes them useful for education, prototyping, aerial photography, and research. A stable aircraft requires continuous measurement of its motion and rapid adjustment of individual motor outputs in response to both pilot commands and disturbances.

This project brings those disciplines together in a custom-built drone. The airframe was designed in CAD, the electronic interconnections were assembled on perforated board, and a custom radio transmitter was prepared using the ESP-NOW RC link transmitter project as a base. The onboard controller uses ESP-FC firmware, an open-source flight-controller implementation for supported Espressif hardware.

## 1.2 Problem Statement

Commercial flight controllers and radio systems can simplify construction, but they may limit a student's ability to inspect, customize, and explain the design. This project addresses the educational challenge of building and integrating a drone from separately designed mechanical, electronic, software, and radio-control subsystems while maintaining a testable and configurable control system.

## 1.3 Aim

To design, assemble, and evaluate a custom multirotor drone with a CAD-designed frame, perforated-board electronics, an ESP-FC-based flight controller, and a custom ESP-NOW transmitter based on `espnow-rclink-tx`.

## 1.4 Objectives

- Design a drone frame in CAD to support the selected motors, electronics, battery, and landing arrangement.
- Assemble and wire the drone electronics on perforated board.
- Configure an appropriate ESP32-based controller and compatible inertial sensor for ESP-FC v0.2.1.
- Build or configure a transmitter based on the `espnow-rclink-tx` design and establish an ESP-NOW control link.
- Configure receiver channels, flight modes, motor outputs, and failsafe behavior.
- Perform documented bench and flight tests, subject to safe operating conditions.
- Record measured performance and identify limitations and possible improvements.

## 1.5 Scope

The project covers the prototype airframe, onboard electrical assembly, flight-controller integration, transmitter-to-receiver control, and verification of the assembled system. ESP-FC v0.2.1 supports several receiver and ESC protocols; this report describes only the protocols actually selected for the prototype. The firmware repository documents Quad-X mixing and does not imply that every feature available in Betaflight Configurator is implemented by ESP-FC.

Autonomous navigation, GPS waypoint flight, altitude hold, obstacle avoidance, and any other function not physically implemented and verified are outside the demonstrated scope. They may be considered as future work, not as completed features.

## 1.6 Contributions and Reused Work

The student-built portions of the project are: the CAD design of the frame, the physical assembly of the drone and its perforated-board electronics, and the custom transmitter [describe the student's changes, enclosure, wiring, PCB/perfboard layout, or configuration]. The flight-controller firmware is based on ESP-FC v0.2.1 by its upstream maintainers. The transmitter software is based on `espnow-rclink-tx` by its upstream author. These dependencies are acknowledged and cited in the References. The report must not describe upstream code as wholly original student software; any code modifications made for this project should be identified separately.

# 2. Background and Related Technologies

## 2.1 Multirotor Flight Control

A multirotor changes its attitude by varying motor thrust. For a conventional four-motor configuration, the flight controller combines collective throttle with roll, pitch, and yaw corrections. The resulting command for each motor depends on the aircraft geometry, motor numbering, rotation direction, and configured mixer. Incorrect motor order, direction, or sensor orientation can make the controller amplify an error instead of correcting it.

## 2.2 Inertial Sensing and Attitude Estimation

An inertial measurement unit typically provides gyroscope measurements and may also provide accelerometer measurements. The gyroscope measures angular rate; integrating these rates estimates orientation but accumulates drift. Accelerometer readings provide a gravity reference when the aircraft is not undergoing strong linear acceleration. Sensor-fusion algorithms combine measurements to estimate attitude. ESP-FC includes multiple fusion implementations, including Madgwick, Mahony, Kalman, and complementary approaches; the selected mode for this build is [enter configured mode].

## 2.3 Feedback Control

The flight controller compares a desired rate or attitude with the measured value and computes a correction. In a PID controller, the terms are proportional to the current error, accumulated error, and rate of change of the measurement. A simplified continuous-time expression is:

$$
u(t) = K_p e(t) + K_i \int_0^t e(\tau)\,d\tau + K_d\frac{d e(t)}{dt}
$$

where $e(t)$ is the control error, $K_p$, $K_i$, and $K_d$ are gains, and $u(t)$ is the control correction. In the firmware, the derivative is computed from measurement changes and the terms can be filtered and limited. The actual gains and filter settings are configurable; enter the values used for this aircraft in Appendix B or attach the exported configuration.

## 2.4 ESP-NOW Radio Link

ESP-NOW is an Espressif wireless communication mechanism that supports direct communication between compatible devices without requiring a Wi-Fi access point or router. The `espnow-rclink-tx` reference transmitter is designed to accept PPM input on GPIO13 and transmit eight RC channels. The ESP-FC documentation describes a built-in ESP-NOW receiver option that binds automatically with a compatible transmitter; its recommended startup order is to power the transmitter before the flight controller. The exact radio range, latency, packet-loss rate, and interference behavior depend on hardware, firmware configuration, environment, and testing, and must be measured rather than assumed.

## 2.5 Open-Source Flight-Controller Software

ESP-FC provides a configurable flight-control firmware for Espressif microcontrollers. The v0.2.1 documentation lists support for sensor interfaces, multiple receiver protocols, motor/ESC output protocols, flight modes, failsafe, configuration through Betaflight Configurator, and blackbox logging. Feature support varies by target and release. The prototype's exact hardware and settings should therefore be reported, rather than inferring them from the full feature list.

# 3. System Design

## 3.1 System Overview

The system is divided into a handheld transmitter and an airborne vehicle. The transmitter supplies pilot channel commands over the ESP-NOW link. On the aircraft, ESP-FC reads the configured receiver input and IMU, estimates attitude, runs control calculations, applies the configured mixer, and sends output signals to the ESCs. The ESCs drive the brushless motors, which generate thrust. A battery powers the propulsion system and, through the project's actual power-distribution/regulator arrangement, the control electronics.

```mermaid
flowchart LR
    Pilot[Pilot controls] --> TX[Custom transmitter]
    TX -->|ESP-NOW, 8 RC channels| RX[ESP-FC receiver input]
    IMU[IMU: exact model to fill in] --> FC[ESP32 flight controller]
    RX --> FC
    FC -->|attitude estimate, PID, mixer| ESC[ESCs]
    ESC --> Motors[Brushless motors and propellers]
    Battery[Flight battery] --> PDB[Power distribution and regulation]
    PDB --> ESC
    PDB --> FC
    Motors -->|aircraft response| IMU
```

**Figure 1.** Functional block diagram of the prototype. Replace or annotate blocks to match the actual wiring and power path.

## 3.2 Functional Requirements

| ID | Requirement | Verification evidence |
|---|---|---|
| FR-01 | Accept pilot control input from the custom transmitter. | Channel monitor / receiver status / test record |
| FR-02 | Measure angular motion using the installed IMU. | Sensor detection and live sensor display |
| FR-03 | Estimate aircraft attitude and calculate control corrections. | Configuration inspection and controlled test |
| FR-04 | Generate independent motor commands using the configured mixer. | Propeller-off motor-output test |
| FR-05 | Disarm or enter configured failsafe behavior when radio input is lost. | Propeller-off receiver-loss test |
| FR-06 | Permit safe configuration and calibration of the flight controller. | Calibration and configuration record |

## 3.3 Mechanical Design

The airframe was designed in [CAD software and version]. The frame layout was selected to mount the flight controller, motors, ESCs, battery, and transmitter/receiver-related components while maintaining structural support and access for maintenance. The design must preserve the intended motor positions and provide enough clearance for propellers, wiring, and the battery.

Complete this section using the final CAD model and as-built frame:

| Parameter | As-built value |
|---|---|
| CAD software/version | [Enter] |
| Frame configuration | [Quad-X / other; identify] |
| Motor-to-motor diagonal | [Enter mm] |
| Frame material | [Enter] |
| Manufacturing process | [3D printed / cut / other] |
| Total aircraft mass without battery | [Enter g] |
| Total take-off mass with battery | [Enter g] |
| Propeller diameter and pitch | [Enter] |

**Figure 2.** Insert a dimensioned CAD rendering or drawing of the frame.  
**Figure 3.** Insert photographs of the fabricated frame and completed aircraft.

## 3.4 Electrical Design

The electronics were assembled on perforated board. This approach supports rapid prototyping and flexible component placement, but requires careful attention to solder-joint quality, vibration resistance, wire strain relief, electrical clearances, and supply decoupling. The board should be fixed securely to the frame, and the IMU should be mounted in the orientation specified in the flight-controller configuration.

The power path must be documented from the battery to the ESCs and from the regulator/BEC to the controller and sensors. Confirm voltage and current limits from component datasheets before operation. Do not connect a battery voltage directly to a low-voltage microcontroller or sensor input unless a correctly rated regulator or divider is present.

| Component | Exact part/model | Quantity | Key specification / connection |
|---|---|---:|---|
| Flight-controller board | [ESP32 board/module] | 1 | [Supply voltage, pin assignments] |
| IMU / gyro | [Exact model and breakout] | 1 | [I2C or SPI; address/CS; mounting orientation] |
| ESC | [Model, current rating, firmware] | [Enter] | [ESC protocol] |
| Brushless motor | [Model / KV] | [Enter] | [Motor position and rotation direction] |
| Propeller | [Model / size] | [Enter] | [CW/CCW assignment] |
| Battery | [Chemistry, cell count, capacity] | 1 | [Nominal and fully charged voltage] |
| Power distribution / regulator | [Exact hardware] | [Enter] | [Output rails and ratings] |
| Transmitter MCU / module | [Exact board/module] | 1 | [Input and power arrangement] |
| Other | [Buzzer, switch, connectors, etc.] | [Enter] | [Purpose] |

**Figure 4.** Insert a clear photograph of the perforated-board assembly.  
**Figure 5.** Insert a wiring diagram showing power rails, ground, sensor bus, receiver/transmitter, and motor outputs.

## 3.5 Transmitter and Communication Design

The transmitter is based on the `espnow-rclink-tx` design. In the upstream design, an ESP32-based external module accepts PPM on GPIO13 and transmits eight RC channels using ESP-NOW. The ESP-FC receiver firmware reads the received channel values through its ESP-NOW input implementation. Record any differences in the student's version, including MCU, PPM source, connector, antenna, enclosure, channel mapping, power supply, firmware changes, and binding behavior.

| Transmitter detail | Project implementation |
|---|---|
| Base project and version/commit | `rtlopez/espnow-rclink-tx`, [tag/commit] |
| MCU / module | [Enter] |
| Pilot input source | [PPM from RC transmitter / direct controls / other] |
| PPM input pin (if used) | [Enter; upstream reference uses GPIO13] |
| Number of channels used | [Enter; reference implementation transmits 8] |
| Power supply | [Enter] |
| Student modifications | [List exact changes or state “no source-code changes”] |
| Binding/startup procedure | [Enter] |

## 3.6 Software Architecture and Control Flow

The aircraft firmware is based on ESP-FC v0.2.1. The repository's main application initializes the model, hardware interfaces, sensor, input, actuator, controller, mixer, logging, and buzzer subsystems. During operation, sensor data is updated; the controller calculates corrections; the mixer combines the stabilized roll, pitch, and yaw commands with thrust; and the ESC driver writes the configured output protocol. Receiver and actuator updates are scheduled using firmware timers. Exact timing depends on the selected target, sensor, and configuration.

The functional sequence is:

1. Read gyro and accelerometer data from the installed sensor.
2. Estimate attitude using the configured fusion mode.
3. Receive and map RC channels, including throttle, roll, pitch, yaw, and auxiliary controls.
4. Check arming state, flight modes, and receiver/failsafe status.
5. Compare setpoints with measured rates or attitude and calculate control corrections.
6. Mix the corrections and throttle according to the configured frame and motor map.
7. Convert motor commands into the configured ESC signal and update outputs.
8. Optionally record telemetry or blackbox data when logging is configured.

The sequence is a functional description, not a guarantee of the exact execution order for every multicore target. Add a timing diagram or measured loop rates if timing is a project evaluation criterion.

## 3.7 Configuration Summary

The following values must be copied from the actual controller configuration rather than inferred from defaults.

| Setting | Configured value |
|---|---|
| ESP-FC release | v0.2.1, [confirm local firmware build] |
| MCU board and target | [Enter] |
| IMU and bus | [Enter] |
| Sensor alignment | [Enter] |
| Receiver mode | ESP-NOW / [confirm] |
| Frame mixer | [Quad-X / other supported configuration] |
| ESC protocol | [Enter] |
| Gyro / PID loop rate | [Enter Hz] |
| Fusion mode | [Enter] |
| Flight modes enabled | [Enter] |
| Failsafe behavior | [Enter] |
| PID profile and gains | [Attach export or summarize] |

# 4. Implementation

## 4.1 Airframe Fabrication and Assembly

The airframe was modeled in CAD, reviewed for component fit and propeller clearance, and fabricated using [manufacturing process]. The motors and electronic assemblies were mounted at the intended locations. During assembly, the following were checked: frame symmetry, motor security, propeller clearance, battery retention, wire routing, and isolation of the flight controller from excessive vibration.

Describe the actual sequence of fabrication and any changes made after the initial CAD design: [add project-specific description]. Include a photograph of the final assembly and, if useful, an annotated CAD drawing.

## 4.2 Perforated-Board Assembly

The electronic circuit was assembled on perforated board by [soldering/interconnection method]. Power and signal wiring were routed according to the final circuit diagram. The assembled board was inspected for solder bridges, loose joints, reversed connectors, exposed conductors, and continuity between supply and ground before applying power.

Document actual voltages at the controller and sensor with the aircraft powered, and state how those values were measured. Include the regulator/BEC ratings and the location of any battery-voltage sensing divider. Do not state that the board is vibration-proof or electrically noise-free unless supported by test evidence.

## 4.3 Flight-Controller Setup

ESP-FC was built or flashed for [target board]. The pin mapping was configured to match the physical wiring. The IMU was detected and calibrated with the aircraft held level; sensor alignment was checked against the model orientation shown by the configurator. The receiver mode, motor protocol, motor ordering, rotation direction, mixer, flight modes, and failsafe were then configured.

Betaflight Configurator compatibility is used as a configuration interface, but ESP-FC is a separate firmware project and does not implement every configurator feature. Only options that the firmware supports and retains should be included as implemented functions in this report.

## 4.4 Transmitter Setup

The transmitter firmware was based on the upstream ESP-NOW RC link transmitter. [Describe whether the base firmware was used unchanged, configured, or modified.] The PPM source and channel order were checked before connecting the transmitter to the aircraft. The transmitter was powered first, followed by the flight controller, as recommended by the ESP-FC wireless documentation. Successful reception was verified by [receiver channel display / other method].

## 4.5 Safety Measures

The following safety steps were applied during development and should be followed during testing:

- Remove propellers for configuration, calibration, wiring checks, and motor-output tests.
- Verify motor order and rotation direction individually before fitting propellers.
- Secure the aircraft and keep people clear during restrained tests.
- Use a suitable battery charger and inspect batteries for damage before use.
- Configure and test receiver-loss behavior with propellers removed.
- Conduct flight tests only in a permitted, open area, with a spotter where appropriate and within local aviation rules.
- Disarm immediately if control response, sensor orientation, motor behavior, or battery condition is uncertain.

# 5. Testing and Results

## 5.1 Test Method

Testing should proceed from low-risk electrical and software checks to controlled flight. Record test conditions, instrument accuracy, firmware/configuration version, battery state, and pass/fail criteria. A test counts as successful only when the stated observation was actually recorded.

## 5.2 Functional Verification

| Test | Procedure | Expected observation | Actual result / evidence |
|---|---|---|---|
| Visual and continuity inspection | Inspect frame, soldering, polarity, and wiring with battery disconnected. | No visible shorts, loose wiring, or mechanical interference. | [Pass/fail; notes] |
| Regulated power check | Power the electronics safely and measure each regulated rail. | Voltage within the connected components' specified limits. | [Measured values] |
| IMU detection | Connect to the configurator or diagnostic output. | Correct sensor is detected and readings change with movement. | [Sensor detected; evidence] |
| Calibration and alignment | Calibrate on a level surface and compare model movement to aircraft movement. | Calibration completes; displayed orientation matches physical movement. | [Result] |
| RC channel response | Move each transmitter control and observe receiver channels. | Correct channel order, direction, and usable range. | [Channel results] |
| Motor mapping | With propellers removed, test one motor output at a time. | Each output drives the motor in its intended position. | [Motor map] |
| Motor rotation | Check each motor with props removed. | Rotation matches the selected propeller and mixer convention. | [CW/CCW results] |
| Arming/disarming | Test the configured arm control with the aircraft restrained and props removed. | Arm/disarm state changes as configured. | [Result] |
| Receiver-loss failsafe | With props removed, interrupt transmitter input. | Configured failsafe/disarm behavior occurs within [limit]. | [Measured time and result] |
| ESP-NOW range/link | Test in a clear area using a defined distance and orientation. | Control remains usable for the intended operating range. | [Distance, conditions, losses] |
| Flight test | Conduct short, controlled flights after all prior checks pass. | Stable response in the tested mode and safe recovery. | [Date, duration, observations] |

## 5.3 Quantitative Performance Results

Enter repeatable measurements. Use multiple runs where practical and report the method. Avoid presenting manufacturer ratings as measurements of the assembled aircraft.

| Metric | Measurement method | Result | Conditions |
|---|---|---|---|
| Take-off mass | Weigh assembled aircraft with flight battery. | [g] | [Scale and battery] |
| Hover/flight duration | Time from take-off to defined landing/low-battery point. | [min:s] | [Battery, payload, flight style] |
| RC link usable distance | Increase distance in a clear area until a defined link criterion is reached. | [m] | [Environment, antenna orientation, criterion] |
| Failsafe activation time | Time from transmitter shutdown to failsafe action. | [ms/s] | [Method; propellers removed] |
| Flight-controller loop rate | Read from controller statistics/configuration. | [Hz] | [Target, sensor bus, configured rate] |
| Current draw | Measure with suitable inline meter under defined conditions. | [A] | [Throttle/load, battery voltage] |
| Battery voltage under load | Measure using telemetry or a calibrated meter. | [V] | [Load condition] |

## 5.4 Results and Discussion

Summarize what the completed tests show, including any failures and corrective changes. Discuss whether the system met the objectives in Section 1.4. Separate observation from interpretation. For example, a single successful hover does not establish long-term reliability, maximum range, or robustness to radio interference.

**Results summary to complete:**  
[State verified outcomes with numbers, test conditions, and evidence. Identify objectives not met and explain why.]

## 5.5 Limitations

The current prototype uses perforated-board wiring rather than a purpose-designed printed circuit board, which can make assembly consistency, vibration resistance, and serviceability dependent on workmanship and mounting. ESP-FC feature availability is target- and release-dependent. ESP-NOW performance is environment-dependent and must be characterized on the actual hardware. The project does not demonstrate autonomous navigation or any other unimplemented capability. Additional limitations observed during testing: [enter].

# 6. Conclusion and Future Work

## 6.1 Conclusion

This project integrated a CAD-designed airframe, perforated-board electronics, ESP-FC v0.2.1 flight-control firmware, and a custom transmitter based on the `espnow-rclink-tx` project. The design brings together mechanical fabrication, embedded systems, sensing, feedback control, motor actuation, and wireless RC communication. The project objectives were [met / partially met], based on the tests reported in Chapter 5.

The principal verified achievements were [list only measured or directly demonstrated achievements]. Remaining issues include [list known issues]. The prototype should be considered an experimental student-built aircraft; performance and safety claims are limited to the recorded tests and operating conditions.

## 6.2 Future Work

- Replace the perforated-board assembly with a compact PCB after validating the circuit and power design.
- Improve vibration isolation, connector retention, and protection of exposed electronics.
- Measure radio-link range, latency, and packet-loss behavior under documented conditions.
- Add systematic blackbox logging and use recorded data for PID and filter tuning.
- Improve transmitter ergonomics, enclosure, channel mapping, and battery monitoring.
- Reduce mass and compare flight time across controlled battery and propeller configurations.
- Add GPS, altitude control, or other advanced capabilities only after separate implementation and verification.

# References

1. R. T. Lopez, **ESP-FC Flight Controller**, release v0.2.1, source repository. Available at: <https://github.com/rtlopez/esp-fc>. Accessed: [date].
2. R. T. Lopez, **ESP-NOW RC Link Transmitter**, source repository. Available at: <https://github.com/rtlopez/espnow-rclink-tx>. Accessed: [date].
3. Espressif Systems, **ESP-NOW**, official documentation. Available at: <https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/network/esp_now.html>. Accessed: [date].
4. Betaflight, **Betaflight Configurator**, source repository and release documentation. Available at: <https://github.com/betaflight/betaflight-configurator>. Accessed: [date].
5. [Add datasheets for the exact MCU board, IMU, ESC, motors, battery, regulator, and other fitted hardware.]
6. [Add CAD software documentation, control-systems references, institutional standards, or other sources actually consulted.]

# Appendices

## Appendix A: As-Built Wiring and Pin Assignment

Insert the final circuit/wiring diagram and complete this table from the aircraft. Do not copy example pinouts unless they match the physical connections.

| Signal/function | Controller pin | Connected component | Notes |
|---|---|---|---|
| IMU bus signals | [Enter] | [Enter] | [I2C/SPI, CS/address] |
| Motor output 1 | [Enter] | [ESC/motor position] | [Protocol] |
| Motor output 2 | [Enter] | [ESC/motor position] | [Protocol] |
| Motor output 3 | [Enter] | [ESC/motor position] | [Protocol] |
| Motor output 4 | [Enter] | [ESC/motor position] | [Protocol] |
| Buzzer / status | [Enter or N/A] | [Enter] | [Polarity] |
| Battery sensing | [Enter or N/A] | [Divider/sensor] | [Scale/calibration] |

## Appendix B: Configuration and Calibration Record

Attach the configuration dump or screenshots for the final tested firmware. Record calibration date, sensor orientation, receiver channel mapping, motor mapping, ESC protocol, flight modes, failsafe settings, loop rate, and PID/filter settings.

## Appendix C: Bill of Materials and Cost

| Item | Description | Quantity | Unit cost | Total cost |
|---|---|---:|---:|---:|
| Frame material / fabrication | [Enter] | [Enter] | [Currency] | [Currency] |
| Flight-controller board | [Enter] | [Enter] | [Currency] | [Currency] |
| IMU | [Enter] | [Enter] | [Currency] | [Currency] |
| ESCs | [Enter] | [Enter] | [Currency] | [Currency] |
| Motors | [Enter] | [Enter] | [Currency] | [Currency] |
| Propellers | [Enter] | [Enter] | [Currency] | [Currency] |
| Battery and power components | [Enter] | [Enter] | [Currency] | [Currency] |
| Transmitter components | [Enter] | [Enter] | [Currency] | [Currency] |
| Wiring, connectors, and other parts | [Enter] | [Enter] | [Currency] | [Currency] |
| **Total** |  |  |  | **[Currency]** |

## Appendix D: Evidence to Include

- Final CAD assembly and dimensioned frame drawing.
- Photographs of the completed drone and perforated-board electronics.
- Wiring diagram and power-distribution diagram.
- Transmitter hardware photograph and its connection to the RC control source.
- Screenshots or logs showing sensor detection, RC channel response, and configuration.
- Propeller-off motor mapping and receiver-loss/failsafe test records.
- Flight-test log with date, location type, battery, duration, and observations.
- ESP-FC and transmitter source versions/commits, plus a concise list of student code changes.