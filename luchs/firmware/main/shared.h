// What the control task (core 1) and the ROS task (core 0) tell each other.
#pragma once
#include <stdbool.h>

#include "drive.h"

typedef struct {
    drive_state_t state;
    bool battery_low;
    float battery_v, supply_v;
    double angle[2];    // wheel angle since start-up, rad, left and right
    double speed[2];    // rad/s
} telemetry_t;

void shared_send_command(float linear, float angular);
telemetry_t shared_get_telemetry(void);
