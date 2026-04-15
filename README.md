# High-Frequency Encoder ISR & RPM Calculation

## Overview

This project implements a system to read a **high-speed wheel encoder (10,000 ticks/sec)** using an **Interrupt Service Routine (ISR)** and compute **RPM in a slower 50 Hz control loop**.
The design ensures efficient handling of fast signals and safe data sharing between ISR and main loop.

**Note:** as there is a strict requirement for handling high-frequency inputs, the ISR is kept minimal and all heavy computation is moved to the main loop.

## Architecture

Encoder (GPIO Interrupt)
 ISR (increments tick counter)
 Shared Variable (volatile)
 Main Loop (50 Hz)
 RPM Calculation

## Implementation

### ISR (Interrupt Service Routine)

* Triggered on GPIO pin edge
* Only increments counter

```
volatile uint32_t tick_count = 0;

void encoder_ISR() {
    tick_count++;
}
```

---

### Main Loop (50 Hz)

* Runs every 20 ms
* Safely reads tick count
* Resets counter
* Computes RPM

```c
void control_loop() {
    uint32_t ticks;

    disable_interrupts();
    ticks = tick_count;
    tick_count = 0;
    enable_interrupts();

    float rpm = (ticks / TICKS_PER_REV) * (60.0 / 0.02);
}
```

---

## Thread Safety

Since both ISR and main loop access `tick_count`, race conditions may occur.

### Solution Used

* `volatile` keyword → prevents compiler optimization issues
* Critical section → interrupts disabled during read

```c
disable_interrupts();
ticks = tick_count;
tick_count = 0;
enable_interrupts();
```

---

## RPM Calculation

RPM is calculated using:

RPM = (ticks / ticks_per_revolution) × (60 / T)

Where:

* ticks = pulses counted in 20 ms
* T = 0.02 sec

---

## Build Instructions

1. Clone the repository:

```
git clone <repo-url>
cd <repo-name>
```



## Run Instructions

1. Connect encoder to GPIO interrupt pin
2. Power the system
3. Run the program
4. Observe RPM output via serial/debug

---

### How to run it 
## type the given commands
```
1. source /opt/ros/jazzy/setup.bash
2. colcon build
3. source install/setup.bash
4. ros2 run rpm_calculator rpm_node
```


## Design Choices

* ISR kept minimal → avoids missing high-speed ticks
* 50 Hz loop → balances responsiveness and stability
* Critical section → ensures safe data transfer
* 32-bit counter → avoids overflow at high tick rates

---

## Limitations

* No filtering → RPM may be noisy at low speed
* Interrupt overhead at very high frequencies
* No direction detection (single channel encoder)

---

## Future Improvements

* Add moving average filter
* Use hardware timer/counter
* Extend for quadrature encoder
* Use RTOS queue for safer communication

---

## Conclusion

This system efficiently handles high-speed encoder inputs and safely computes RPM in a slower loop, making it suitable for real-time embedded and robotics applications.
