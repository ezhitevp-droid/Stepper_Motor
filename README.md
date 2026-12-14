# ESP32 Stepper Motor Position Control Using A4988

## Project Overview

This project demonstrates precise position control of a bipolar stepper motor using an ESP32 microcontroller and A4988 motor driver.

The system accepts angular commands through the Serial Monitor and converts them into step pulses to rotate the motor to the requested position.

The project also explores full-step operation, microstepping, motor direction control and torque characteristics.

The complete circuit and motor movement are demonstrated using the Wokwi simulator.

## Project Objectives

- Interface a stepper motor with ESP32 using the A4988 driver.
- Control motor direction and position.
- Rotate the motor to specific angular positions.
- Understand full-step and microstep operation.
- Calculate the number of pulses required for a given angle.
- Understand the relationship between microstepping and motor torque.

## Components Required

| Component | Quantity |
|---|---:|
| ESP32 DevKit V1 | 1 |
| A4988 Stepper Motor Driver | 1 |
| Bipolar Stepper Motor | 1 |
| Jumper Wires | As required |

## Circuit Connections

| A4988 Pin | ESP32 Connection |
|---|---|
| VDD | 3V3 |
| GND | GND |
| STEP | GPIO 18 |
| DIR | GPIO 19 |
| ENABLE | GPIO 5 |
| MS1 | 3V3 |
| MS2 | 3V3 |
| MS3 | 3V3 |
| RESET | Connected to SLEEP |
| SLEEP | Connected to RESET |

The motor coils are connected to the A4988 motor output terminals.

**Communication:** Digital STEP and DIR signals.

## Software and Tools

- Arduino IDE
- Wokwi Simulator
- ESP32 Board Package
- A4988 Stepper Motor Driver
- Embedded C++

## Working Principle

1. ESP32 receives an angular position command through Serial Monitor.
2. The program calculates the number of required motor steps.
3. The DIR pin determines the direction of rotation.
4. The STEP pin generates pulses for the A4988 driver.
5. The A4988 energizes the motor coils in the required sequence.
6. The motor rotates to the commanded position.
7. The ESP32 displays the calculated position and movement details.

## Microstepping Configuration

The project uses 1/16 microstepping.

For a typical 1.8° step-angle motor:

- Full steps per revolution: 200
- Microstepping ratio: 1/16
- Pulses per revolution: 3200
- Angular increment per commanded microstep: 0.1125°

### Position Calculation

Number of pulses:

Steps = (Target Angle / 360) × 200 × 16

Example for 90°:

Steps = (90 / 360) × 3200

Steps = 800 pulses

## Supported Motor Commands

| Serial Input | Expected Movement |
|---|---|
| 90 | 90° Clockwise |
| 180 | 180° Clockwise |
| -90 | 90° Anticlockwise |
| -180 | 180° Anticlockwise |
| 360 | One complete revolution |

## Key Features

- Angular position control.
- Clockwise and anticlockwise rotation.
- STEP and DIR signal generation.
- 1/16 microstepping configuration.
- Serial Monitor-based motor commands.
- Calculated position tracking.
- Wokwi circuit simulation.

## Project Folder Structure

```text
ESP32-Stepper-Motor-Control/
│
├── sketch.ino
├── diagram.json
├── README.md
│
└── images/
    ├── circuit-diagram.png
    ├── wokwi-simulation.png
    ├── serial-monitor.png
    └── motor-position.png
```

## How to Run

1. Open the project in Wokwi.
2. Add the ESP32, A4988 driver and bipolar stepper motor.
3. Connect the components according to the circuit diagram.
4. Copy the Arduino sketch into sketch.ino.
5. Start the simulation.
6. Open Serial Monitor at 115200 baud.
7. Enter an angular command such as 90, 180 or -90.
8. Observe the simulated motor movement.

## Understanding Torque

Torque is the rotational force produced by the motor.

- Full-step operation provides stronger individual step positioning.
- Microstepping improves smoothness and reduces vibration.
- Increasing motor load requires sufficient torque.
- Driver current must be configured according to motor specifications.

Microstepping does not automatically increase the motor's holding torque or guarantee equivalent mechanical accuracy.

## Applications

- CNC machines.
- 3D printers.
- Robotics and robotic arms.
- Automated positioning systems.
- Camera positioning mechanisms.
- Industrial automation.

## Learning Outcomes

- ESP32 GPIO programming.
- Stepper motor interfacing.
- A4988 motor driver operation.
- Digital pulse generation.
- Position calculation.
- Microstepping concepts.
- Motor direction and torque fundamentals.

## Limitations

- The simulation demonstrates commanded position rather than encoder-measured position.
- Actual torque and coil-current behaviour require physical hardware testing.
- Missed motor steps can cause real-world position errors.
- Wokwi motor simulation does not reproduce all physical motor characteristics.

## Conclusion

This project provides practical experience in controlling a stepper motor using an ESP32 and A4988 driver. It demonstrates how digital pulses can be converted into angular movement and introduces important concepts used in precision motion-control applications.

**Project Domain:** Embedded Systems | Motor Control | Robotics | Automation | ESP32
