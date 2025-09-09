# 🚗 Integrative Project 1 – INF1900 – Polytechnique Montréal  
### Team 6174  

## 👩‍💻 Team members  
- Lily-Rose Arès  
- Charlotte Capistran-Champoux  
- Anaelle Mathé  
- Hana Taha  

---

## 📖 Project presentation  
This project was the final evaluation of the **INF1900** course at Polytechnique Montréal.  

The objective was to design and program an autonomous robot based on an **ATmega324PA** microcontroller, capable of completing a predefined track while adapting to several constraints.  

---

## 🎯 Objectives  
The robot had to:  
- Follow a black line using optical sensors.  
- Detect and avoid obstacles.  
- React to button presses to determine the directions at checkpoints **B** and **C**.  
- Emit sounds using a piezoelectric buzzer.  
- Recognize two possible starting points (**A** or **J**).  
- Finish its run exactly at its starting position.  

![Circuit](./circuit.png)  

---

## 🛠️ Development approach  
We followed a **modular architecture**: each functionality was developed and tested separately before being integrated into the global state machine.  

### Debugging methods  
- Unit testing for each module.  
- Visual feedback with **LEDs**.  
- Serial outputs through **USART** (`DEBUG_PRINT`).  
- Final integration only after validating each module independently.  

---

## 🔄 State machine  
The navigation of the robot is governed by a **finite state machine**.  

Main states:  
- `WAIT_BEFORE_START` → waiting for button selections at points B and C.  
- `FOLLOW_PATH` → automatic detection of the starting point (A or J).  
- `POINT_B / POINT_C` → turning decisions based on button inputs.  
- `LOOP (House)` → loop navigation including obstacle management.  
- `GRID_KLM / GRID_NOP` → grid navigation with obstacle-based decisions.  
- `END` → stop sequence with LED and sound signals.  

---

## 📂 File structure  

### 📂 `Projet/exec/`  
- `main.cpp` → main program, object instantiation, infinite loop with `StateMachine::update`.  
- `Constants.h` → definition of pins, speeds, and delays.  
- `LineDetector.cpp` / `LineDetector.h` → line sensor management (intersections, loss, last direction).  
- `ObstacleDetector.cpp` / `ObstacleDetector.h` → obstacle detection using ADC.  
- `navigation.cpp` / `navigation.h` → movement functions (forward, turn, correction, intersection counting).  
- `stateMachine.cpp` / `stateMachine.h` → global state machine handling scenarios A/J and all sections.  
- `Makefile` → compilation and installation of the executable.  

### 📂 `Projet/lib/`  
Library containing all hardware and utility modules:  
- `Button.cpp` / `Button.h` → button handling (input, debounce, interrupts).  
- `Can.cpp` / `Can.h` → interface with the ADC converter.  
- `Debug.h` → debugging/printing macros using USART.  
- `Direction.h` → direction enumeration (`LEFT`, `RIGHT`, `FORWARD`, `BACKWARD`, `NONE`).  
- `Interruptions.cpp` / `Interruptions.h` → external interrupts configuration and handling.  
- `LED.cpp` / `LED.h` → LED control (red/green, blinking).  
- `Memoire_24.cpp` / `Memoire_24.h` → external EEPROM memory handling.  
- `Motor.cpp` / `Motor.h` → motor control (PWM + direction).  
- `Sound.cpp` / `Sound.h` → sound and melody generation via piezoelectric buzzer.  
- `Timer.cpp` / `Timer.h` , `Timer0.h` , `Timer1.h` , `Timer2.h` → timer management.  
- `Usart.cpp` / `Usart.h` → serial communication (send/receive data).  

The `Makefile` builds all files into a static library **`libRobot.a`**, used by the executable.  

---

## 🔌 Hardware connections  

| Component             | Microcontroller pins |
|-----------------------|-----------------------|
| **Line sensors**      | PA0 → left, PA1 → center-left, PA2 → center, PA3 → center-right, PA4 → right |
| **Obstacle sensor**   | PA7 |
| **LEDs**              | PB0, PB1 |
| **Buttons**           | PD2 (INT0), PD3 (INT1) |
| **Motors**            | PWM → PD4 (left), PD5 (right) ; Direction → PD6 (left), PD7 (right) |
| **Piezoelectric**     | PB2, PB3 |

---

## ▶️ Getting started  

1. **Power the robot**  
   - 6 × AA batteries (1.5 V)  
   - 1 × 9V battery  

2. **Compile and install**  
   - In `lib/`:  
     ```bash
     make clean
     make
     ```  
   - Then in `exec/`:  
     ```bash
     make clean
     make install
     ```  

3. **Run the track**  
   - Disconnect the USB cable.  
   - Place the robot at the chosen starting point (**A** or **J**).  

---

## 📸 Robot images  
![Robot](./robotImage.jpg)  

---

## ✅ Results  
- The robot successfully completed the course while respecting all constraints.  
- Decisions at points B and C were correctly interpreted.  
- Obstacle detection allowed the robot to adapt its path in the loop and the grid.  
- **Project highlights**:  
  - Clear and modular code architecture.  
  - Robust finite state machine.  
  - Effective feedback for debugging and user interaction (LEDs, sounds, USART).  
