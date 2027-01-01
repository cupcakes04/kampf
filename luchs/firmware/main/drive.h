// Speed control and every safety rule. No hardware access in here, so that
// test/test_drive.c can run it on a PC.
#pragma once
#include <stdbool.h>
#include <stdint.h>

typedef enum {
    DRIVE_NO_SUPPLY,        // stop button pressed, START not pressed yet, or no battery
    DRIVE_WAIT_FOR_ZERO,    // supply is back, but the computer still asks for the old speed
    DRIVE_READY,            // follows commands
    DRIVE_JAMMED,           // a driven wheel didn't turn. Cleared by the stop button
    DRIVE_RUNAWAY,          // a wheel ran by itself. Cleared by the stop button
    DRIVE_BATTERY_UNREADABLE,
    DRIVE_BATTERY_EMPTY,    // stays until the robot is switched off
} drive_state_t;

typedef struct {
    int32_t counts[2];      // encoder totals, left and right. May wrap around
    float battery_v;
    float supply_v;         // motor supply, after the stop relay
    bool new_command;       // a command arrived since the last step
    float linear, angular;  // that command, m/s and rad/s
} drive_input_t;

typedef struct {
    float output[2];        // -1 to 1, left and right. 0 brakes the motor
    bool brake_high;        // brake with both driver inputs on instead. See update_runaway()
} drive_output_t;

typedef struct {
    drive_state_t state;
    bool battery_low;
    float battery_v;        // filtered
    float speed[2];         // measured wheel speed, m/s, filtered

    // private
    bool started;
    int32_t last_counts[2];
    float command_age;
    float command_linear, command_angular;
    float linear, angular;  // after the acceleration limit
    float integral[2];
    float jam_time[2];
    int32_t jam_counts[2];
    int jam_direction[2];
    float runaway_time[2];
    bool runaway;
    bool supply_on;
    float supply_time;      // how long the supply has disagreed with supply_on
    float low_time, empty_time;
} drive_t;

void drive_init(drive_t *d);
drive_output_t drive_step(drive_t *d, const drive_input_t *in, float dt);
const char *drive_state_name(drive_state_t state);
