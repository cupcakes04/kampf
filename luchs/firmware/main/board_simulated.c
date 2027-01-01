// Stands in for board.c, to try the firmware on a bare ESP32 with only a USB
// cable. It never drives a motor pin. Chosen with "./build.sh simulated".
#include "board.h"

#include <math.h>

#include "config.h"
#include "esp_timer.h"

static float speed[2], position[2], wanted[2];
static int64_t last_us;

void board_motors_off(void) {}

void board_init(void) { last_us = esp_timer_get_time(); }

void board_set_outputs(const float output[2], bool brake_high)
{
    for (int i = 0; i < 2; i++) wanted[i] = brake_high ? 0 : output[i];
}

void board_read(int32_t counts[2], float *battery_v, float *supply_v)
{
    int64_t now = esp_timer_get_time();
    float dt = fminf((now - last_us) * 1e-6f, 0.05f);
    last_us = now;
    for (int i = 0; i < 2; i++) {
        float push = fabsf(wanted[i]) > FRICTION_OUTPUT ? wanted[i] - copysignf(FRICTION_OUTPUT, wanted[i]) : 0;
        speed[i] += (push * NO_LOAD_SPEED - speed[i]) * dt / (0.1f + dt);
        position[i] += speed[i] * dt;
        counts[i] = (int32_t)(position[i] / ((float)M_PI * WHEEL_DIAMETER_M) * COUNTS_PER_WHEEL_TURN);
    }
    *battery_v = *supply_v = NOMINAL_VOLTS;
}
