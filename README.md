# FreeRTOS Multitasking Visualisation System

**Course:** UNLOX | Embedded Systems Training (Week 5 – Minor Project)  
**Platform:** ESP32 / Wokwi Simulator (FreeRTOS)

---

## 1. Project Objective
This project demonstrates how **FreeRTOS** executes multiple independent tasks concurrently on a microcontroller. Instead of running code sequentially in a single super-loop, three separate tasks run at different intervals using non-blocking `vTaskDelay()` calls and task priorities.

---

## 2. Task Design

| Task | Activity | Interval | Priority | Visible Result |
| :--- | :--- | :--- | :--- | :--- |
| **Task 1 – LED Task** | Toggle LED 1 (GPIO 2) | 500 ms | 2 (High) | Red LED blinks quickly |
| **Task 2 – Status Task** | Toggle LED 2 (GPIO 4) | 1 second | 1 (Low) | Green LED blinks slowly |
| **Task 3 – Monitor Task** | Print status/counter over UART | 2 seconds | 1 (Low) | Serial Monitor displays status messages |

---

## 3. What is an RTOS and a Task?
* **RTOS (Real-Time Operating System):** An RTOS is a lightweight operating system designed for embedded systems that manages hardware resources and schedules tasks with strict timing predictability. Its **scheduler** decides which task runs on the CPU at any given moment.
* **Task:** A task is an independent, self-contained thread of execution (usually an infinite loop) that performs a specific job. Using `vTaskDelay()`, a task enters the *Blocked* state while waiting, allowing other tasks to use the CPU without halting the entire system.

---

## 4. Simulation Output & Screenshots

### Hardware / Wokwi Circuit (LED 1 & LED 2 Blinking)
![LED 1 Blinking](simulation_led1.png)
![LED 2 Blinking](simulation_led2.png)

### Serial Monitor Output
![Serial Monitor Output](serial_monitor.png)

---

## 5. Experiment & Observation
**Experiment:** Changed `Task 1 (LED Task)` delay from `500 ms` to `200 ms`, and also tested changing task priorities.

**Observation:**
1. **Changing Delay:** Reducing Task 1's delay to `200 ms` made LED 1 blink noticeably faster, while LED 2 (1 second) and the Serial Monitor (2 seconds) continued running at their exact original intervals without any interference. This proves `vTaskDelay()` is non-blocking.
2. **Changing Priority:** When Task 1 was given a higher priority (`2`) than Task 2 (`1`), the scheduler always gave CPU preference to Task 1 whenever both tasks became ready at the exact same millisecond. Because all tasks yield the CPU using `vTaskDelay()`, lower-priority tasks still executed smoothly without starvation.

---

**Submitted by:** Sumit Kumar
