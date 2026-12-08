# Non-Blocking Timer Control System

An Arduino-based embedded systems project demonstrating non-blocking programming using `millis()` to schedule multiple independent tasks at different time intervals.

## Project Overview

This project extends a basic automatic light control system by introducing non-blocking task scheduling.

The Arduino Uno performs two independent operations:

1. **Light Monitoring:** Reads an LDR sensor and controls an external LED based on the detected light intensity.
2. **System Heartbeat:** Toggles the Arduino's built-in LED to indicate that the system is running.

Both operations execute at different time intervals without using `delay()` in the main loop.

## Components Used

- Arduino Uno
- LDR (Light Dependent Resistor) sensor module
- Red LED
- 220Ω resistor
- Wokwi online simulator

## Circuit Connections

| Component | Pin | Arduino Connection |
|---|---|---|
| LDR Module | VCC | 5V |
| LDR Module | GND | GND |
| LDR Module | AO | A0 |
| LDR Module | DO | Not connected |
| External LED | Anode (+) | Digital Pin 9 through 220Ω resistor |
| External LED | Cathode (-) | GND |
| Built-in LED | D13 | Internal Arduino LED |

## Non-Blocking Implementation

The project uses the Arduino `millis()` function to track elapsed time and schedule independent operations.

Unlike `delay()`, which pauses program execution, `millis()` allows the main loop to continue executing while checking whether individual tasks are due.

### Task 1: Sensor Monitoring

- Interval: 500 milliseconds
- Reads the LDR analog output through pin A0.
- Compares the sensor reading against a threshold of 500.
- Switches the external LED ON when darkness is detected.
- Switches the external LED OFF when sufficient light is detected.

### Task 2: System Heartbeat

- Interval: 1000 milliseconds
- Toggles the Arduino's built-in LED.
- Provides a visual indication that the system is operating.
- Runs independently of the sensor monitoring task.

## Timer Mechanism

The Arduino Uno uses Timer0 internally to maintain the time count returned by `millis()`.

Timer0 generates periodic interrupts, allowing the Arduino core to maintain elapsed time.

The program uses this timer-based timekeeping mechanism to schedule its operations without introducing blocking delays.

Two separate timing variables are maintained:

- `previousSensorMillis`
- `previousHeartbeatMillis`

Each task independently checks the elapsed time using:

`currentMillis - previousMillis >= interval`

This approach also handles the rollover of the unsigned `millis()` counter safely for the intervals used in this project.

## Timing Configuration

| Operation | Interval | Frequency |
|---|---:|---:|
| LDR Sensor Monitoring | 500 ms | 2 times/second |
| Heartbeat LED Toggle | 1000 ms | 1 toggle/second |

Both operations can execute during the same loop iteration when their scheduled intervals coincide.

## Why Non-Blocking Code?

Using `delay()` would pause the execution of the main loop for the specified duration.

This can prevent other operations from being checked and executed at their intended intervals.

By using `millis()` and independent timing variables:

- The processor does not deliberately wait between scheduled tasks.
- Multiple operations can be managed within the same loop.
- Each operation maintains its own timing schedule.
- The program remains responsive to changing sensor conditions.

## Testing and Results

The implementation was tested using the Wokwi Arduino simulator.

The following behaviours were verified:

- Sensor readings were displayed through the Serial Monitor at approximately 500 ms intervals.
- The built-in LED toggled at approximately 1000 ms intervals.
- Both operations continued executing independently.
- Both tasks were observed executing during the same loop iteration.
- No `delay()` function was used in the main loop.

Timestamp messages were temporarily included in the Serial Monitor to observe and verify task execution intervals.

## Simulation

The project was developed and tested using the Wokwi online simulator.

**Wokwi Simulation:** [Insert your Task 02 Wokwi project link here]

## How to Run

1. Open the Wokwi simulation using the project link.
2. Start the simulation.
3. Open the Serial Monitor to observe sensor readings and task timestamps.
4. Adjust the LDR illumination to observe the external LED responding to light conditions.
5. Observe the Arduino's built-in LED toggling independently.
6. Compare the timestamps to understand the two scheduling intervals.

## Files in This Repository

- `sketch.ino` – Arduino source code implementing non-blocking task scheduling.
- `diagram.json` – Wokwi circuit configuration and component connections.
- `README.md` – Project documentation and explanation.

## Concepts Demonstrated

- Non-blocking programming
- Timer-based scheduling
- Arduino `millis()` function
- Timer0 and hardware timer interrupts
- Independent periodic tasks
- Analog sensor interfacing
- Digital output control
- Embedded C++ programming

---

**Platform:** Arduino Uno | **Simulator:** Wokwi | **Programming Language:** Embedded C++
