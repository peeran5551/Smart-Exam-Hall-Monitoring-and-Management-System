<div align="center">

# Smart Exam Hall Monitoring & Management System

### Automated Examination Countdown, Environmental Monitoring & RTC Event Logging on ARM7 (LPC2148)

*An NXP LPC2148 (ARM7TDMI-S) embedded system that automates examination scheduling and countdowns, renders remaining minutes on multiplexed 7-segment displays, monitors hall temperature via an LM35 sensor, provides three-tier LED and buzzer alerts, and logs exact RTC start/end timestamps.*

![MCU](https://img.shields.io/badge/MCU-LPC2148%20ARM7TDMI--S-0b6efd)
![Language](https://img.shields.io/badge/language-Embedded%20C-555555)
![IDE](https://img.shields.io/badge/IDE-Keil%20%C2%B5Vision-orange)
![Sensor](https://img.shields.io/badge/sensor-LM35%20Analog-d6336c)
![Display](https://img.shields.io/badge/display-LCD%20%2B%202x%207--Segment-2e8b57)
![Status](https://img.shields.io/badge/status-tested%20on%20hardware-brightgreen)

<img src="docs/images/hardware_setup.jpg" alt="Smart Exam Hall Monitoring System running on the LPC2148 ARM7 development board" width="760">

</div>

---

## Table of Contents

1. [Overview](#1-overview)
2. [Key Features](#2-key-features)
3. [System Architecture & Block Diagram](#3-system-architecture--block-diagram)
4. [Hardware Specifications](#4-hardware-specifications)
5. [Firmware Architecture](#5-firmware-architecture)
6. [Project Workflow](#6-project-workflow)
7. [Getting Started](#7-getting-started)
8. [Using the Device](#8-using-the-device)
9. [Output & Hardware Results](#9-output--hardware-results)
10. [Troubleshooting](#10-troubleshooting)
11. [Known Limitations & Future Work](#11-known-limitations--future-work)
12. [Repository Structure](#12-repository-structure)
13. [Acknowledgements & Author](#13-acknowledgements--author)

---

## 1. Overview

**Aim.** Design and build an automated **Smart Exam Hall Monitoring and Management System** on the **NXP LPC2148** microcontroller to eliminate manual timekeeping errors, provide clear multi-stage visual and audible warnings to candidates, monitor ambient hall temperature, and generate verifiable Real-Time Clock (RTC) start and end logs.

**How it works.** During normal standby (`idle`), the LPC2148 reads its on-chip **RTC** ($32.768\text{ kHz}$ crystal) and samples an **LM35** analog temperature sensor via **ADC0 (`AD0.1`)**, displaying live time (`HH:MM:SS`), date (`DD/MM/YYYY`), and room temperature ($^\circ\text{C}$) on a character LCD. Pressing **Switch-1 (`EINT0`)** opens a password-protected **4×4 matrix keypad** configuration menu where an invigilator can update the RTC, set the examination start time, configure the examination duration ($01\text{–}99\text{ minutes}$), or change the admin PIN. Once the RTC matches the programmed start time, the firmware logs the exact start timestamp, initiates a countdown driven by **Timer0** ($1\text{ ms}$ ISR tick), multiplexes remaining minutes onto **two common-anode 7-segment displays**, and manages **Green**, **Yellow**, and **Red** status LEDs. **Switch-2 (`EINT1`)** allows pause/resume control during unexpected interruptions, and at `00` minutes the **buzzer** sounds for $5\text{ seconds}$ while the LCD displays the logged start and end timestamps.

---

## 2. Key Features

| | Feature |
|---|---|
| 🕒 | **Live RTC & Environmental Monitoring:** Continuously displays current RTC time (`HH:MM:SS`), date (`DD/MM/YYYY`), and LM35 ambient room temperature ($^\circ\text{C}$) on the character LCD. |
| 🔐 | **Password-Protected Configuration (`EINT0`):** Switch-1 triggers a secured 4×4 keypad menu requiring a 4-digit admin PIN (default: `1234`, with 3-attempt lockout) before modifying settings. |
| 🔢 | **Multiplexed 7-Segment Countdown:** Displays remaining examination minutes (`00–99`) on two common-anode 7-segment displays refreshed every $5\text{ ms}$ inside the Timer0 ISR. |
| 🚦 | **Three-Level LED Warning System:** Green LED (`> 10 min`), Yellow LED (`2–10 min`), and Red LED (`1 min` & exam completion) provide unmistakable visual time alerts. |
| 🔔 | **End-of-Exam Audible Alert:** Activates a buzzer on `P1.29` for $5\text{ seconds}$ when the countdown reaches `00`. |
| ⏸️ | **Interrupt-Driven Pause / Resume (`EINT1`):** Switch-2 cleanly pauses and resumes the countdown timer from the exact second during hall announcements or technical interruptions. |
| 📋 | **Automatic RTC Start & End Logging:** Captures exact RTC timestamps when the exam begins and finishes, displaying both records on the `EXAM OVER` LCD screen for administrative verification. |
| 🛡️ | **Non-Blocking & ISR-Safe Design:** Uses timestamp-based switch debouncing ($200\text{ ms}$ window) and atomic `IOSET0`/`IOCLR0` GPIO writes so 7-segment multiplexing never corrupts LCD transfers. |

---

## 3. System Architecture & Block Diagram

<div align="center">
  <<img width="1060" height="620" alt="block_diagram" src="https://github.com/user-attachments/assets/7af59568-693d-4cd5-ae0d-831cbea79f3f" />
>
</div>

> *Tip: Export `block_diagram.png` from `project_diagrams.html` and save it under `docs/images/system_block_diagram.png`.*

### Architecture Breakdown

* **Core Controller (`LPC2148 ARM7TDMI-S`):** Powered by a $5\text{ V}$ regulated supply (stepped down on-board to $3.3\text{ V}$), running at $\text{CCLK} = 60\text{ MHz}$ and $\text{PCLK} = 15\text{ MHz}$. Coordinates the finite state machine (`idle`, `cfg`, `ex_runing`, `ex_end`), peripheral drivers, and interrupt service routines.
* **User Input & Interrupt Controls:**
  * **4×4 Matrix Keypad:** Scanned via **GPIO** (`P1.16–P1.19` rows, `P1.20–P1.23` columns) for masked password input, RTC date/time entry, and exam duration setup.
  * **Switch-1 (`EINT0` on `P0.1`):** Falling-edge external interrupt (VIC channel 14) that enters the password-protected configuration menu or resets the `EXAM OVER` screen.
  * **Switch-2 (`EINT1` on `P0.3`):** Falling-edge external interrupt (VIC channel 15) that toggles Pause/Resume during an active examination.
* **Environmental Sensing:**
  * **LM35 Precision Temperature Sensor:** Connected to **ADC0 Channel 1 (`P0.28` / `AD0.1`)**, outputting $10\text{ mV}/^\circ\text{C}$ converted by the 10-bit SAR ADC ($V_{\text{ref}} = 3.3\text{ V}$).
* **Displays & Status Indicators:**
  * **Character LCD:** Driven in 8-bit parallel mode via **GPIO** (`P0.8–P0.15` data bus, `P0.4` RS, `P0.5` EN) to show live clock, temperature, remaining time, menus, and start/end logs.
  * **Two Multiplexed 7-Segment Displays:** Common-anode modules driven via `P0.16–P0.23` and digit-select lines `P1.24–P1.25`, refreshed every $5\text{ ms}$ by **Timer0**.
  * **Three-Color Status LEDs & Buzzer:** Active-low Green (`P1.26`), Yellow (`P1.27`), and Red (`P1.28`) LEDs plus an active-high Buzzer (`P1.29`).

---

## 4. Hardware Specifications

### 4.1 Bill of Materials

| Component | Description / Role | Interface |
|---|---|---|
| **LPC2148 Development Board** | Vector India *ARM7 Development Board* ($12\text{ MHz}$ crystal, PLL $\times 5 \rightarrow 60\text{ MHz}$) | Core MCU |
| **Character LCD (16×2 / 20×4)** | HD44780-compatible alphanumeric display | GPIO (8-bit parallel) |
| **2-Digit 7-Segment Display** | Common-anode multiplexed LED display (`00–99` min) | GPIO + Timer0 ISR |
| **4×4 Matrix Keypad** | 16-key tactile matrix for PIN & parameter entry | GPIO (4×4 scan) |
| **Push-Switches (SW1 & SW2)** | Tactile switches for Menu (`EINT0`) and Pause (`EINT1`) | External Interrupts |
| **LM35 Temperature Sensor** | Linear analog temperature sensor ($10\text{ mV}/^\circ\text{C}$) | ADC0 (`AD0.1`) |
| **LEDs (Green, Yellow, Red)** | Three-level examination time warning indicators | GPIO (Active Low) |
| **Piezo Buzzer** | Audible alarm triggered when remaining time reaches `00` | GPIO (Active High) |
| **Power & Programmer** | $5\text{ V}$ DC adapter + USB-UART / DB-9 cable for Flash Magic ISP | UART0 |

### 4.2 Pin Mapping (`*_defines.h` & `mini_project_main.c`)

| Peripheral / Signal | LPC2148 Pin(s) | Configuration & Notes |
|---|---|---|
| **Switch-1 (Config Menu)** | `P0.1` (`EINT0`) | Falling-edge IRQ, VIC Channel 14 (`200 ms` debounce) |
| **Switch-2 (Pause / Resume)** | `P0.3` (`EINT1`) | Falling-edge IRQ, VIC Channel 15 (`200 ms` debounce) |
| **LCD Control (`RS` / `EN`)** | `P0.4` / `P0.5` | GPIO outputs (`RW` tied to GND) |
| **LCD Data Bus (`D0–D7`)** | `P0.8` – `P0.15` | 8-bit parallel data interface (atomic `IOSET0`/`IOCLR0`) |
| **7-Segment Data (`a–dp`)** | `P0.16` – `P0.23` | Common-anode segment lines |
| **LM35 Analog Input (`AD0.1`)** | `P0.28` (`CH1`) | 10-bit ADC input, ADC clock $= 3.75\text{ MHz}$ |
| **Keypad Rows (`R1–R4`)** | `P1.16` – `P1.19` | GPIO outputs |
| **Keypad Columns (`C1–C4`)** | `P1.20` – `P1.23` | GPIO inputs (`'c'`=Cancel, `'D'`=Backspace, `'='`=Enter) |
| **7-Segment Digit Selects** | `P1.24` (`DSEL1`), `P1.25` (`DSEL2`) | Multiplexed every $5\text{ ms}$ ($100\text{ Hz}$ refresh) |
| **Green / Yellow / Red LEDs** | `P1.26` / `P1.27` / `P1.28` | GPIO outputs (Active Low) |
| **Buzzer Alarm** | `P1.29` | GPIO output (Active High) |

### 4.3 Clock & Timer Configuration

| Parameter | Setting | Resulting Frequency / Period |
|---|---|---|
| **External Crystal ($F_{\text{OSC}}$)** | $12\text{ MHz}$ | Base system oscillator |
| **System Clock ($\text{CCLK}$)** | PLL Multiplier $\times 5$ | $60\text{ MHz}$ |
| **Peripheral Clock ($\text{PCLK}$)** | `VPBDIV = 0` ($\text{CCLK} / 4$) | $15\text{ MHz}$ |
| **Timer0 Tick (`timer_dly_seg.c`)** | `T0PR = 14999`, `T0MR0 = 1` | $1\text{ ms}$ system tick (`ms_tick`), $5\text{ ms}$ 7-seg refresh |
| **RTC Clock (`rtc_defines.h`)** | External $32.768\text{ kHz}$ crystal (`CCR = 0x11`) | $1\text{ Hz}$ hardware calendar & timekeeping |

---

## 5. Firmware Architecture

```text
┌────────────────────────────────────────────────────────────────────────────────┐
│  APPLICATION LAYER                                                             │
│    mini_project_main.c   Finite State Machine (idle, cfg, ex_runing, ex_end),  │
│                          LED threshold controller, buzzer & RTC event logging  │
├────────────────────────────────────────────────────────────────────────────────┤
│  HARDWARE ABSTRACTION / DRIVERS                                                │
│    rtc.c             On-chip RTC init, time/date read-write & LCD formatting   │
│    lcd.c             Atomic 8-bit character LCD driver                         │
│    seg .c            Common-anode 7-segment LUT & ISR multiplexing             │
│    timer_dly_seg.c   Timer0 1 ms system tick & 5 ms 7-segment refresh ISR      │
│    kpm.c             4x4 keypad scanner, masked PIN input & numeric input      │
│    interrupt.c       VIC configuration & debounced ISRs for EINT0 and EINT1    │
│    adc.c / lm35.c    10-bit SAR ADC conversion & LM35 Celsius/Fahrenheit math  │
│    delay.c           Software microsecond/millisecond/second delay routines    │
├────────────────────────────────────────────────────────────────────────────────┤
│  CONFIGURATION & HEADERS                                                       │
│    types.h   defines.h   *_defines.h (pin mappings, opcodes & clock macros)    │
├────────────────────────────────────────────────────────────────────────────────┤
│  HARDWARE PERIPHERALS (LPC2148)                                                │
│    On-Chip RTC, Timer0, ADC0, EINT0, EINT1, GPIO (Port 0 & Port 1), VIC        │
└────────────────────────────────────────────────────────────────────────────────┘
```

### 5.1 Interrupt Service Routines (ISRs)

| Interrupt Source | VIC Channel | Behavior |
|---|---|---|
| **Timer0 MR0** | Channel 4 (Slot 0) | Increments `ms_tick` every $1\text{ ms}$ and calls `refreshSeg()` every $5\text{ ms}$ to multiplex tens and units digits. |
| **EINT0 (`P0.1`)** | Channel 14 (Slot 1) | Verifies pin state with a $200\text{ ms}$ non-blocking debounce window and sets `menu_flag = 1`. |
| **EINT1 (`P0.3`)** | Channel 15 (Slot 2) | Verifies pin state with a $200\text{ ms}$ non-blocking debounce window and sets `pause_flag = 1`. |

---

## 6. Project Workflow

<div align="center">
  <<img width="1060" height="980" alt="workflow_chart" src="https://github.com/user-attachments/assets/1db613fb-2dd1-4268-8f3e-2ec14f06802c" />
>
</div>

> *Tip: Export `workflow_chart.png` from `project_diagrams.html` and save it under `docs/images/examhall_workflow.png`.*

### 6.1 Step-by-Step Execution Flow

1. **Power-On & Peripheral Initialization:**
   * Configures LEDs (off/high) and buzzer (off/low), initializes **RTC, 7-Segment, LCD, ADC0, 4×4 Keypad, Timer0 ($1\text{ ms}$ tick), EINT0,** and **EINT1**, and displays the startup splash screen.
2. **Idle Monitoring State (`idle`):**
   * Every $1\text{ second}$, reads the RTC and LM35 sensor to update live Time (`HH:MM:SS`), Date (`DD/MM/YYYY`), and Room Temperature ($^\circ\text{C}$) on the LCD.
   * Compares current RTC `hour:min:sec` against the scheduled exam start time (`ex_start_hour:ex_start_min:00`).
3. **Secured Configuration State (`cfg` via `EINT0`):**
   * Pressing **Switch-1** prompts for the 4-digit admin password (`1234` default, masked with `*`).
   * Upon authentication, the invigilator can:
     * **`[1]` RTC_EDIT:** Update current RTC Time (`HH:MM`) or Date (`DD/MM/YYYY`).
     * **`[2]` SET_EXAM_TIME:** Configure Exam Start Time (`00–23` hr, `00–59` min) and Exam Duration (`01–99` min).
     * **`[3]` EDIT_PASSWORD:** Change the 4-digit admin PIN after verifying the current PIN (locks out after 3 failed attempts).
     * **`[4]` EXIT:** Return to `idle` monitoring.
4. **Examination Running State (`ex_runing`):**
   * Automatically captures and stores `log_start_hr:log_start_min:log_start_sec` from the RTC.
   * Displays remaining minutes (`00–99`) on the **two multiplexed 7-segment displays** and updates the LCD every second.
   * **Three-Level LED Warning Logic:**
     * `remaining_time > 10` $\rightarrow$ **Green LED ON**
     * `2 <= remaining_time <= 10` $\rightarrow$ **Yellow LED ON**
     * `remaining_time == 1` $\rightarrow$ **Red LED ON**
   * **Pause / Resume (`EINT1`):** Pressing **Switch-2** toggles `paused`, freezing `sec_cnt` and showing `EXAM PAUSED` on the LCD until pressed again.
5. **Examination Completion State (`ex_end`):**
   * When `remaining_time` reaches `00`, logs `log_end_hr:log_end_min:log_end_sec` from the RTC.
   * Keeps the **Red LED ON**, activates the **Buzzer for $5\text{ seconds}$**, and displays `EXAM OVER` along with both logged `START` and `END` RTC timestamps until **Switch-1 (`EINT0`)** is pressed to return to `idle`.

---

## 7. Getting Started

### 7.1 Prerequisites

* **Keil µVision (ARM MDK)** to compile the LPC2148 C project
* **Flash Magic** (or compatible NXP ISP programmer) + USB-UART / DB-9 serial cable
* **LPC2148 Development Board** with $12\text{ MHz}$ main crystal and $32.768\text{ kHz}$ RTC crystal

### 7.2 Pin Verification Before Building

Before compiling, confirm that the GPIO pin definitions in `lcd_defines.h` and `seg_defines.h` match your development board's schematic:

```c
/* lcd_defines.h */
#define RS              4       /* P0.4 */
#define EN              5       /* P0.5 */
#define data            8       /* P0.8 - P0.15 */

/* seg_defines.h */
#define CA7SEG_2_MUX    16      /* P0.16 - P0.23 */
#define DSEL1           24      /* P1.24 */
#define DSEL2           25      /* P1.25 */
```

### 7.3 Build & Flash

1. Open `project.uvproj` in **Keil µVision** (target device: **NXP LPC2148**).
2. Verify *Options for Target* $\rightarrow$ *Target* $\rightarrow$ *Xtal (MHz)* is set to **`12.0`** and *Output* $\rightarrow$ *Create HEX File* is checked.
3. Press **`F7`** (*Build Target*) to compile all `.c` files with zero errors and generate `project.hex`.
4. Put the LPC2148 board into **ISP programming mode** (hold `ISP` switch, press `RESET`), open **Flash Magic**, select `LPC2148` and `12 MHz`, load `project.hex`, and click **Start**.
5. Switch back to **Run mode** and press **Reset**.

---

## 8. Using the Device

1. **Power-On & Standby:** Turn on the board. After the 1-second welcome banner, the LCD displays live `TIME`, `DATE`, `TEMP`, and `STATUS: READY`.
2. **Configuring an Exam:** Press **Switch-1 (`EINT0`)**, enter `1234` followed by `=`, select **`2.SET_EXAM_TIME`**, enter the start hour/minute and duration (`01–99` min), and select **`4.EXIT`**.
3. **Automated Start:** When the RTC clock reaches the configured start minute (`:00` seconds), the countdown begins automatically, the 7-segment display shows the remaining minutes, and the **Green LED** illuminates.
4. **Handling Interruptions:** Press **Switch-2 (`EINT1`)** to pause the timer during announcements; press **Switch-2** again to resume seamlessly.
5. **End-of-Exam Verification:** At `00` minutes, the buzzer sounds for $5\text{ seconds}$ and the LCD displays the exact `START` and `END` RTC timestamps. Press **Switch-1** to clear the alert and return to standby.

---

## 9. Output & Hardware Results

<div align="center">
  <img src="docs/images/hardware_stepwise_output.png" alt="Step-by-step LCD and 7-segment hardware output across system states" width="820">
</div>

### Verification Test Cases

| Test ID | Test Scenario | Input / Action | Expected System Behavior | Status |
|---|---|---|---|---|
| **TC-01** | Idle Monitoring | Power ON / Reset | Splash screen for $1\text{ s}$, then live RTC Time, Date, and LM35 Temp ($^\circ\text{C}$). | ✅ Passed |
| **TC-02** | Password Security | Press SW1 (`EINT0`), enter wrong PIN + `=` | Displays `WRONG PASSWORD` and returns cleanly to Idle mode. | ✅ Passed |
| **TC-03** | Exam Configuration | Press SW1, enter `1234=`, set start time & `15` min duration | Saves schedule and displays target start time & duration on Idle screen. | ✅ Passed |
| **TC-04** | LED Alert Thresholds | Run `15` min examination | Green LED (`15–11` min), Yellow LED (`10–2` min), Red LED (`1` min). | ✅ Passed |
| **TC-05** | Pause / Resume | Press SW2 (`EINT1`) mid-exam; press again | Countdown freezes (`EXAM PAUSED`); second press resumes exact count. | ✅ Passed |
| **TC-06** | Exam End & Logging | Countdown reaches `00` | Red LED ON, Buzzer sounds $5\text{ s}$, LCD shows `EXAM OVER` with `START` & `END` RTC logs. | ✅ Passed |

---

## 10. Troubleshooting

| Symptom | Probable Cause | Recommended Fix |
|---|---|---|
| Blank LCD or garbled characters | Pin mismatch on `RS`, `EN`, or `D0–D7` | Verify `lcd_defines.h` pin numbers and adjust the LCD contrast potentiometer. |
| 7-Segment shows wrong digits or ghosting | Common-cathode hardware vs. common-anode LUT | Invert `seg_LUT[]` bytes (`~0xC0`, etc.) in `seg .c` if using common-cathode displays. |
| RTC time does not increment | Missing $32.768\text{ kHz}$ crystal or backup battery | Set `#define CPU LPC2129` in `rtc_defines.h` to clock the RTC from `PCLK` prescaler instead. |
| Switch-1 or Switch-2 unresponsive | Missing pull-up resistor on `P0.1` / `P0.3` | Ensure external pull-ups ($10\text{ k}\Omega$) pull `P0.1` and `P0.3` HIGH when unpressed. |
| Temperature reads `0.00°C` or `330.00°C` | LM35 wired to wrong ADC channel | Verify LM35 `Vout` is connected to `P0.28` (`AD0.1` / `CH1`) and `GND`/`VCC` are not reversed. |

---

## 11. Known Limitations & Future Work

* **Volatile Exam Logs & PIN:** Custom admin PINs and exam start/end timestamps are currently stored in SRAM and reset on power loss. Adding an **I²C/SPI EEPROM (`24C02` / `25LC512`)** will persist logs and passwords across power cycles.
* **UART Log Export:** Adding a **UART0** serial print routine (`9600 bps`) at exam completion would allow direct CSV logging to a PC or thermal receipt printer.
* **Temperature Threshold Alarm:** Extending the LM35 monitor to trigger a high-temperature warning if hall temperature exceeds $35^\circ\text{C}$.

---

## 12. Repository Structure

```text
Smart-Exam-Hall-Monitoring-LPC2148/
├── README.md
├── .gitignore                           # Ignores Keil build artifacts (*.o, *.crf, *.axf, *.hex)
├── docs/
│   ├── project_diagrams.html            # Interactive SVG/PNG generator for Block Diagram & Workflow
│   └── images/
│       ├── hardware_setup.jpg           # LPC2148 board & peripherals setup photo
│       ├── system_block_diagram.png     # Hardware architecture block diagram
│       ├── examhall_workflow.png        # Firmware finite state machine flowchart
│       └── hardware_stepwise_output.png # Step-by-step LCD & 7-segment test results
└── firmware/
    ├── project.uvproj                   # Keil µVision project file
    ├── Startup.s                        # ARM7 startup & PLL clock configuration
    ├── mini_project_main.c              # Main FSM, LED/buzzer alerts & RTC start/end logging
    ├── rtc.c / rtc.h / rtc_defines.h    # On-chip RTC driver & LCD formatting
    ├── lcd.c / lcd.h / lcd_defines.h    # Atomic 8-bit character LCD driver
    ├── seg .c / seg.h / seg_defines.h   # Multiplexed 7-segment display driver
    ├── timer_dly_seg.c / timer.h        # Timer0 1 ms tick & 5 ms 7-segment refresh ISR
    ├── kpm.c / kpm.h / kpm_defines.h    # 4x4 matrix keypad scanner & masked PIN input
    ├── interrupt.c / .h / _defines.h    # VIC setup & debounced ISRs for EINT0 and EINT1
    ├── adc.c / adc.h / adc_defines.h    # 10-bit SAR ADC driver
    ├── lm35.c / lm35.h                  # LM35 Celsius & Fahrenheit conversion routines
    ├── delay.c / delay.h                # Blocking microsecond/millisecond/second delays
    └── defines.h / types.h              # Bitwise macros & fixed-width embedded data types
```

---

## 13. Acknowledgements & Author

* **Project Guidance & Lab Hardware:** Vector India Embedded Systems Programme (*Batch V25HE9B4 — ARM7 LPC2148 Development Board*).
* **Datasheets & Tools:** NXP Semiconductors (LPC2148 User Manual), Texas Instruments (LM35 Precision Centigrade Temperature Sensor), Keil µVision MDK, and Flash Magic.

**Author:** `<Your Name>` — `<Your Email / GitHub Profile Link>`

**License:** MIT License
