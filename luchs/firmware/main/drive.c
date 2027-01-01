#include "drive.h"

#include <math.h>
#include <string.h>

#include "config.h"

#define METRES_PER_COUNT ((float)M_PI * WHEEL_DIAMETER_M / COUNTS_PER_WHEEL_TURN)

static float clamp(float x, float limit) { return fminf(fmaxf(x, -limit), limit); }

static float approach(float from, float to, float step) { return from + clamp(to - from, step); }

static bool plausible(float volts) { return volts >= PLAUSIBLE_MIN_V && volts <= PLAUSIBLE_MAX_V; }

void drive_init(drive_t *d)
{
    memset(d, 0, sizeof *d);
    d->state = DRIVE_NO_SUPPLY;
    d->command_age = COMMAND_TIMEOUT_S;
}

// Forget the old speed, so that nothing jumps when driving starts again.
static void reset_motion(drive_t *d)
{
    d->command_linear = d->command_angular = 0;
    d->linear = d->angular = 0;
    d->integral[0] = d->integral[1] = 0;
}

static void update_supply(drive_t *d, float volts, float dt)
{
    // A reading that is too high means a broken measuring wire, so it counts as off.
    bool now_on = volts <= PLAUSIBLE_MAX_V && volts >= (d->supply_on ? SUPPLY_OFF_V : SUPPLY_ON_V);
    if (now_on == d->supply_on) {
        d->supply_time = 0;
        return;
    }
    d->supply_time += dt;
    if (d->supply_time >= (now_on ? SUPPLY_ON_DELAY_S : SUPPLY_OFF_DELAY_S)) {
        d->supply_on = now_on;
        d->supply_time = 0;
    }
}

static void update_battery(drive_t *d, float volts, float dt)
{
    if (!plausible(volts)) {
        d->battery_v = volts;
        d->low_time = d->empty_time = 0;
        return;
    }
    if (!plausible(d->battery_v)) d->battery_v = volts;
    d->battery_v += (volts - d->battery_v) * dt / (BATTERY_FILTER_S + dt);

    d->low_time = d->battery_v < BATTERY_WARN_V ? d->low_time + dt : 0;
    d->empty_time = d->battery_v < BATTERY_EMPTY_V ? d->empty_time + dt : 0;
    if (d->low_time >= BATTERY_DELAY_S) d->battery_low = true;
    if (d->battery_v > BATTERY_WARN_V + 0.2f) d->battery_low = false;
}

static void update_speed(drive_t *d, const int32_t counts[2], float dt)
{
    for (int i = 0; i < 2; i++) {
        int32_t moved = (int32_t)((uint32_t)counts[i] - (uint32_t)d->last_counts[i]);
        d->last_counts[i] = counts[i];
        float speed = moved * METRES_PER_COUNT / dt;
        d->speed[i] += (speed - d->speed[i]) * dt / (SPEED_FILTER_S + dt);
    }
}

static void update_state(drive_t *d, const drive_input_t *in)
{
    if (d->empty_time >= BATTERY_DELAY_S) d->state = DRIVE_BATTERY_EMPTY;
    if (d->state == DRIVE_BATTERY_EMPTY) return;

    if (!d->supply_on) {
        // Only a press of the stop button gets here after a jam, so someone is present.
        d->state = DRIVE_NO_SUPPLY;
        d->jam_time[0] = d->jam_time[1] = 0;
        return;
    }
    if (d->state == DRIVE_JAMMED || d->state == DRIVE_RUNAWAY) return;
    if (!plausible(in->battery_v)) {
        d->state = DRIVE_BATTERY_UNREADABLE;
        return;
    }
    if (d->state == DRIVE_NO_SUPPLY || d->state == DRIVE_BATTERY_UNREADABLE) {
        d->state = DRIVE_WAIT_FOR_ZERO;
    }
    if (d->state == DRIVE_WAIT_FOR_ZERO) {
        // A program that never stopped sending its old speed must not move the robot.
        // It has to ask for zero first, or go quiet.
        bool zero = in->new_command && in->linear == 0 && in->angular == 0;
        if (zero || d->command_age >= COMMAND_TIMEOUT_S) d->state = DRIVE_READY;
    }
}

// True if a wheel has been driven for too long without turning the right way.
// Time only counts while driven, and only real movement clears it. So a jammed
// wheel can't hide behind short commands.
static bool wheel_jammed(drive_t *d, int i, float output, int32_t counts, float dt)
{
    if (output == 0) return false;
    int direction = output > 0 ? 1 : -1;
    if (direction != d->jam_direction[i]) {
        d->jam_direction[i] = direction;
        d->jam_counts[i] = counts;
    }
    int32_t moved = (int32_t)((uint32_t)counts - (uint32_t)d->jam_counts[i]) * direction;
    if (moved >= JAM_MIN_COUNTS) {
        d->jam_counts[i] = counts;
        d->jam_time[i] = 0;
        return false;
    }
    d->jam_time[i] += dt;
    return d->jam_time[i] >= JAM_TIME_S;
}

static float wheel_output(drive_t *d, int i, float target, float dt)
{
    if (fabsf(target) < 0.003f) {
        d->integral[i] = 0;
        return 0;
    }
    float expected = target / NO_LOAD_SPEED * (NOMINAL_VOLTS / d->battery_v) + copysignf(FRICTION_OUTPUT, target);
    float error = target - d->speed[i];
    d->integral[i] = clamp(d->integral[i] + SPEED_KI * error * dt, MAX_CORRECTION);
    return clamp(expected + clamp(SPEED_KP * error + d->integral[i], MAX_CORRECTION), 1.0f);
}

// If a signal wire comes off the motor driver, that input may read as "on" and the
// wheel runs, whatever the output is. Switching both inputs of each motor on brakes
// it (MDD3A datasheet, table 3), and it only needs the wire that is still there.
static void update_runaway(drive_t *d, drive_output_t *out, float dt)
{
    if (!d->supply_on) {
        d->runaway = false;
        d->runaway_time[0] = d->runaway_time[1] = 0;
        return;
    }
    for (int i = 0; i < 2; i++) {
        bool alone = out->output[i] == 0 && fabsf(d->speed[i]) > RUNAWAY_SPEED;
        d->runaway_time[i] = alone ? d->runaway_time[i] + dt : 0;
        if (d->runaway_time[i] >= RUNAWAY_TIME_S) d->runaway = true;
    }
    if (!d->runaway) return;
    reset_motion(d);
    out->output[0] = out->output[1] = 0;
    out->brake_high = true;
    // An empty battery stays visible, because the computer has to shut down.
    if (d->state != DRIVE_BATTERY_EMPTY) d->state = DRIVE_RUNAWAY;
}

static drive_output_t control(drive_t *d, const drive_input_t *in, float dt)
{
    drive_output_t out = {0};
    if (!d->started) {
        d->started = true;
        memcpy(d->last_counts, in->counts, sizeof d->last_counts);
        memcpy(d->jam_counts, in->counts, sizeof d->jam_counts);
    }

    update_speed(d, in->counts, dt);
    update_supply(d, in->supply_v, dt);
    update_battery(d, in->battery_v, dt);

    bool valid = in->new_command && isfinite(in->linear) && isfinite(in->angular);
    d->command_age = valid ? 0 : d->command_age + dt;

    drive_state_t before = d->state;
    update_state(d, in);

    if (d->state != DRIVE_READY || before != DRIVE_READY) {
        reset_motion(d);
        if (d->state != DRIVE_READY) return out;
    }
    if (valid) {
        d->command_linear = in->linear;
        d->command_angular = in->angular;
    }
    if (d->command_age >= COMMAND_TIMEOUT_S) {
        reset_motion(d);
        return out;
    }

    // Slow both wheels by the same factor if one would be too fast, to keep the curve.
    const float half = WHEEL_SEPARATION_M / 2;
    float fastest = fabsf(d->command_linear) + fabsf(d->command_angular) * half;
    float scale = fastest > MAX_WHEEL_SPEED ? MAX_WHEEL_SPEED / fastest : 1.0f;
    d->linear = approach(d->linear, d->command_linear * scale, MAX_LINEAR_ACCEL * dt);
    d->angular = approach(d->angular, d->command_angular * scale, MAX_ANGULAR_ACCEL * dt);

    const float target[2] = {d->linear - d->angular * half, d->linear + d->angular * half};
    bool jammed = false;
    for (int i = 0; i < 2; i++) {
        out.output[i] = wheel_output(d, i, target[i], dt);
        if (wheel_jammed(d, i, out.output[i], in->counts[i], dt)) jammed = true;
    }
    if (jammed) {
        d->state = DRIVE_JAMMED;
        reset_motion(d);
        out.output[0] = out.output[1] = 0;
    }
    return out;
}

drive_output_t drive_step(drive_t *d, const drive_input_t *in, float dt)
{
    drive_output_t out = control(d, in, dt);
    update_runaway(d, &out, dt);
    return out;
}

const char *drive_state_name(drive_state_t state)
{
    switch (state) {
    case DRIVE_NO_SUPPLY: return "NO_SUPPLY";
    case DRIVE_WAIT_FOR_ZERO: return "WAIT_FOR_ZERO";
    case DRIVE_READY: return "READY";
    case DRIVE_JAMMED: return "JAMMED";
    case DRIVE_RUNAWAY: return "RUNAWAY";
    case DRIVE_BATTERY_UNREADABLE: return "BATTERY_UNREADABLE";
    case DRIVE_BATTERY_EMPTY: return "BATTERY_EMPTY";
    }
    return "UNKNOWN";
}
