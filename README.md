# Blind Maze Solver — Autonomous Arduino Robot

An autonomous maze-solving robot powered by an **Arduino Uno** that navigates unknown grid mazes in real time without pre-scanned maps. By combining a **5-sensor infrared (IR) array**, **right-hand-on-wall priority logic**, and **dead-reckoning (x, y) coordinate tracking**, the robot detects junctions, tracks its spatial orientation, and finds the exit dynamically.

## Simulation & Project Poster


https://github.com/user-attachments/assets/74e54af1-9d31-46fa-9d02-f43f9654b184

📄 **<img width="1920" height="1080" alt="Final Page" src="https://github.com/user-attachments/assets/c9f4fbf9-25a1-4fe6-b7f1-1f725a706a40" />**

---

## How the Robot "Thinks"

Unlike maze solvers that pre-scan an entire map before moving, this robot makes real-time decisions at every intersection using three core systems:

### 1. 5-Sensor Line & Junction Detection
Five IR sensors (`L`, `LM`, `M`, `RM`, `R`) read the line geometry underneath the chassis to classify intersections in real time:
* **Junction Types Detected:** Straight (`ST`), Left (`L`), Right (`R`), Left/Right T-Junction (`LR`), Middle-Left (`ML`), Middle-Right (`MR`), Four-Way (`FD`), and Dead-End (`DE`).

### 2. Right-Hand-on-Wall Turn Priority
At every detected junction, the robot evaluates available paths in strict priority order:
1. **Turn Right** (if an open right path is detected)
2. **Go Straight** (if right is unavailable)
3. **Turn Left** (if right and straight are blocked)
4. **Turn Around** (at dead-ends)

### 3. Real-Time Coordinate & Orientation Tracking
The robot maintains its live position on a Cartesian grid `(x, y)` alongside its cardinal facing direction (`North`, `East`, `South`, `West`):
* **Starting State:** Initializes at `(0, 0)` facing a default cardinal direction.
* **Rotation:** Left and right turns update the cardinal orientation (`N/E/S/W`) while holding coordinates steady until forward movement resumes.
* **Translation:** Moving forward updates `x` or `y` based on current heading until the predefined **Goal Coordinate** is reached.

---

## Hardware Architecture

* **Microcontroller:** Arduino Uno
* **Sensors:** 5× Infrared (IR) Line Sensors (`L`, `LM`, `M`, `RM`, `R`)
* **Actuators & Drive:** 2× Hobby Gearmotors, 4-Wheel Chassis
* **Power & Control:** H-Bridge Motor Driver, 5V Voltage Regulator, 9V/5V Power Supply, 3× Breadboards
* **Language:** C++ (Arduino IDE)

---

## Repository Contents

* **`maze_solving1.ino`** – Embedded Arduino firmware controlling the physical robot, polling the 5-IR sensor array, and driving the motors via the H-Bridge.
* **`ThinkingProcess.cpp`** – Interactive C++ console simulation verifying `(x, y)` coordinate tracking and junction turn priority.
* **`Final Page.pdf`** – Complete project poster featuring the wiring schematic, turn-state diagrams, maze path trace, and logic output.
* **`Maze_Simulation.mp4`** – Simulation video demonstrating real-time maze navigation.
