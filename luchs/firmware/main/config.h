// Every number that describes luchs. "MEASURE" marks values that are estimates
// until the real parts are here.
#pragma once

// --- Pins, original ESP32 (30-pin DevKit). 16 and 17 stay free for the arm's servo bus ---
#define PIN_LEFT_A 25          // motor driver M1A
#define PIN_LEFT_B 26          // motor driver M1B
#define PIN_RIGHT_A 32         // motor driver M2A
#define PIN_RIGHT_B 33         // motor driver M2B
#define PIN_LEFT_ENC_A 18
#define PIN_LEFT_ENC_B 19
#define PIN_RIGHT_ENC_A 21
#define PIN_RIGHT_ENC_B 22
// Battery voltage is on pin 34 (ADC1 channel 6), motor supply on pin 35 (channel 7).

// Set to 1 if a wheel's encoder counts down while that wheel rolls the robot forward.
#define LEFT_ENC_REVERSED 0    // MEASURE
#define RIGHT_ENC_REVERSED 0   // MEASURE

// --- Body ---
#define WHEEL_DIAMETER_M 0.0809f        // MEASURE
#define WHEEL_SEPARATION_M 0.200f       // MEASURE
#define COUNTS_PER_WHEEL_TURN 3960.0f   // 11 pulses x 4 edges x 90:1 gearbox. MEASURE

// --- Speed limits ---
#define MAX_WHEEL_SPEED 0.40f    // m/s. The motors reach about 0.45 without load
#define MAX_LINEAR_ACCEL 0.5f    // m/s^2
#define MAX_ANGULAR_ACCEL 3.0f   // rad/s^2

// --- Speed control. Tuned on a simulated motor only. MEASURE ---
#define NO_LOAD_SPEED 0.45f      // m/s at full output and NOMINAL_VOLTS
#define NOMINAL_VOLTS 12.0f
#define FRICTION_OUTPUT 0.05f    // output needed just to start turning
#define SPEED_KP 1.0f            // output per m/s
#define SPEED_KI 6.0f            // output per m
#define MAX_CORRECTION 0.4f      // limits how hard a wheel pushes when it doesn't follow
#define SPEED_FILTER_S 0.03f

// --- Safety rules: see "Safety rules" in luchs/README.md ---
#define COMMAND_TIMEOUT_S 0.5f
#define JAM_TIME_S 1.0f
#define JAM_MIN_COUNTS 20        // about 1.3 mm of wheel travel, in the driven direction
#define CONTROL_WATCHDOG_MS 300
#define RUNAWAY_SPEED 0.05f      // m/s. A wheel this fast while its output is 0...
#define RUNAWAY_TIME_S 0.5f      // ...for this long is running by itself

#define SUPPLY_ON_V 9.0f         // motor supply counts as on above this...
#define SUPPLY_OFF_V 8.0f        // ...and as off below this
#define SUPPLY_ON_DELAY_S 0.3f
#define SUPPLY_OFF_DELAY_S 0.03f

#define BATTERY_WARN_V 10.8f
#define BATTERY_EMPTY_V 10.5f
#define BATTERY_DELAY_S 3.0f
#define BATTERY_FILTER_S 0.5f
#define PLAUSIBLE_MIN_V 6.0f     // outside this range, the measuring wire is broken
#define PLAUSIBLE_MAX_V 14.0f

// --- Voltage measuring: 47 k over 10 k ---
// Correct each scale with a multimeter: new = old x meter reading / reported voltage.
#define BATTERY_SCALE 5.7f       // MEASURE
#define SUPPLY_SCALE 5.7f        // MEASURE

// --- Timing ---
#define CONTROL_PERIOD_MS 10
#define UART_BAUD 460800
