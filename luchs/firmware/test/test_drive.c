// Runs the drive logic on a PC against a simulated robot, one fault at a time.
// Build and run with test/run.sh.
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "config.h"
#include "drive.h"

#define DT 0.01f
#define COUNTS_PER_METRE (COUNTS_PER_WHEEL_TURN / ((float)M_PI * WHEEL_DIAMETER_M))

typedef struct {
    drive_t d;
    drive_output_t out;
    float speed[2];     // true wheel speed, m/s
    float position[2];  // m
    float battery, supply;
    bool blocked[2];        // wheel can't turn
    bool encoder_dead[2];   // one signal wire missing: the count only flickers
    bool encoder_reversed[2];
    int loose_high[2];      // 1 or 2: the driver's input A or B has lost its wire and reads as on
    bool sending;           // the computer repeats its command at 20 Hz
    float linear, angular;
    int step;
    float peak_output;
} robot_t;

static int failures, checks;
#define CHECK(x) do { checks++; if (!(x)) { failures++; printf("  FAILED line %d: %s\n", __LINE__, #x); } } while (0)

static void robot_init(robot_t *r)
{
    memset(r, 0, sizeof *r);
    drive_init(&r->d);
    r->battery = r->supply = 12.0f;
}

static void step(robot_t *r)
{
    drive_input_t in = {.battery_v = r->battery, .supply_v = r->supply};
    for (int i = 0; i < 2; i++) {
        float counts = r->position[i] * COUNTS_PER_METRE * (r->encoder_reversed[i] ? -1 : 1);
        in.counts[i] = r->encoder_dead[i] ? r->step % 2 : (int32_t)lroundf(counts);
    }
    if (r->sending && r->step % 5 == 0) {
        in.new_command = true;
        in.linear = r->linear;
        in.angular = r->angular;
    }
    r->out = drive_step(&r->d, &in, DT);
    for (int i = 0; i < 2; i++) {
        // What the driver's two inputs do, averaged over the PWM. Both on is a brake.
        float a = r->out.brake_high ? 1 : fmaxf(r->out.output[i], 0);
        float b = r->out.brake_high ? 1 : fmaxf(-r->out.output[i], 0);
        if (r->loose_high[i] == 1) a = 1;
        if (r->loose_high[i] == 2) b = 1;
        float o = a - b;
        r->peak_output = fmaxf(r->peak_output, fabsf(o));
        // Output 0 brakes the motor; friction takes the first 5%.
        float push = fabsf(o) > 0.05f ? o - copysignf(0.05f, o) : 0;
        float settles_at = 0.45f * push * r->supply / 12.0f;
        if (r->blocked[i]) r->speed[i] = 0;
        else r->speed[i] += (settles_at - r->speed[i]) * DT / 0.1f;
        r->position[i] += r->speed[i] * DT;
    }
    r->step++;
}

static void run(robot_t *r, float seconds)
{
    for (int n = (int)lroundf(seconds / DT); n > 0; n--) step(r);
}

static bool outputs_off(const robot_t *r) { return r->out.output[0] == 0 && r->out.output[1] == 0; }

// Switched on, START pressed, driving straight at 0.2 m/s.
static void robot_driving(robot_t *r)
{
    robot_init(r);
    run(r, 1.5f);
    r->sending = true;
    r->linear = 0.2f;
    run(r, 2);
}

static void test_start_up(void)
{
    robot_t r;
    robot_init(&r);
    step(&r);
    CHECK(outputs_off(&r) && r.d.state == DRIVE_NO_SUPPLY);
    run(&r, 2);
    CHECK(outputs_off(&r) && r.d.state == DRIVE_READY);
    CHECK(r.position[0] == 0);
}

static void test_follows_speed(void)
{
    const float volts[] = {12.6f, 12.0f, 10.9f};
    const float speeds[] = {0.03f, 0.1f, 0.2f, 0.35f, -0.2f};
    for (int v = 0; v < 3; v++) {
        for (int s = 0; s < 5; s++) {
            robot_t r;
            robot_init(&r);
            r.battery = r.supply = volts[v];
            run(&r, 1.5f);
            r.sending = true;
            r.linear = speeds[s];
            run(&r, 3);
            CHECK(r.d.state == DRIVE_READY);
            CHECK(fabsf(r.speed[0] - speeds[s]) < 0.01f);
            CHECK(fabsf(r.speed[1] - speeds[s]) < 0.01f);
        }
    }
}

static void test_turning_and_limits(void)
{
    robot_t r;
    robot_driving(&r);
    r.linear = 0;
    r.angular = 1.0f;  // to the left
    run(&r, 3);
    CHECK(fabsf(r.speed[0] + 0.1f) < 0.01f && fabsf(r.speed[1] - 0.1f) < 0.01f);

    r.linear = 1.0f;   // far too fast: both wheels slow down by the same factor
    r.angular = 2.0f;
    run(&r, 4);
    CHECK(r.speed[1] < 0.41f);
    CHECK(fabsf(r.speed[0] / r.speed[1] - 0.8f / 1.2f) < 0.05f);
}

static void test_acceleration(void)
{
    robot_t r;
    robot_init(&r);
    run(&r, 1.5f);
    r.sending = true;
    r.linear = 0.4f;
    run(&r, 0.4f);
    CHECK(r.speed[0] < 0.22f);
    run(&r, 2);
    r.linear = -0.4f;  // full reversal must not look like a jam
    run(&r, 4);
    CHECK(r.d.state == DRIVE_READY && r.speed[0] < -0.37f);
}

static void test_commands_stop(void)
{
    robot_t r;
    robot_driving(&r);
    CHECK(!outputs_off(&r));
    r.sending = false;
    run(&r, 0.4f);
    CHECK(!outputs_off(&r));
    run(&r, 0.1f);
    CHECK(outputs_off(&r));
    run(&r, 5);
    CHECK(outputs_off(&r));
    r.sending = true;  // and it drives again when commands return
    run(&r, 2);
    CHECK(fabsf(r.speed[0] - 0.2f) < 0.01f);
}

static void test_forgets_old_effort(void)
{
    // Drive hard against a load, go quiet, then resume: the first push must be gentle.
    robot_t r;
    robot_driving(&r);
    r.d.integral[0] = r.d.integral[1] = MAX_CORRECTION;
    r.sending = false;
    run(&r, 2);
    r.peak_output = 0;
    r.sending = true;
    run(&r, 0.05f);
    CHECK(r.peak_output > 0 && r.peak_output < 0.15f);
}

static void test_bad_numbers(void)
{
    const float bad[] = {NAN, INFINITY, -INFINITY};
    for (int i = 0; i < 3; i++) {
        robot_t r;
        robot_driving(&r);
        r.linear = bad[i];
        run(&r, 0.6f);
        CHECK(outputs_off(&r));
        r.linear = 0.2f;
        r.angular = bad[i];
        run(&r, 1);
        CHECK(outputs_off(&r));
    }
}

static void test_jam(void)
{
    for (int wheel = 0; wheel < 2; wheel++) {
        robot_t r;
        robot_driving(&r);
        r.blocked[wheel] = true;
        r.peak_output = 0;
        run(&r, 1.1f);
        CHECK(r.d.state == DRIVE_JAMMED && outputs_off(&r));
        CHECK(r.peak_output < 0.95f);

        r.blocked[wheel] = false;  // stays off, even with a zero command in between
        r.linear = 0;
        run(&r, 1);
        r.linear = 0.2f;
        run(&r, 5);
        CHECK(r.d.state == DRIVE_JAMMED && outputs_off(&r));

        r.supply = 0;  // stop button, then START
        run(&r, 1);
        CHECK(r.d.state == DRIVE_NO_SUPPLY);
        r.linear = 0;
        r.supply = 12;
        run(&r, 1);
        r.linear = 0.2f;
        run(&r, 2);
        CHECK(r.d.state == DRIVE_READY && fabsf(r.speed[wheel] - 0.2f) < 0.01f);
    }
}

static void test_jam_with_short_commands(void)
{
    robot_t r;
    robot_init(&r);
    run(&r, 1.5f);
    r.blocked[0] = r.blocked[1] = true;
    r.sending = true;
    float driven = 0;
    for (int i = 0; i < 4000 && r.d.state != DRIVE_JAMMED; i++) {
        r.linear = (i / 30) % 2 ? 0 : ((i / 60) % 2 ? 0.2f : -0.2f);
        step(&r);
        if (!outputs_off(&r)) driven += DT;
    }
    CHECK(r.d.state == DRIVE_JAMMED);
    CHECK(driven < 1.1f);
}

static void test_encoder_faults(void)
{
    for (int wheel = 0; wheel < 2; wheel++) {
        robot_t r;
        robot_driving(&r);
        r.encoder_dead[wheel] = true;
        run(&r, 1.2f);
        CHECK(r.d.state == DRIVE_JAMMED && outputs_off(&r));

        robot_init(&r);
        r.encoder_reversed[wheel] = true;
        run(&r, 1.5f);
        r.sending = true;
        r.linear = 0.1f;
        run(&r, 1.2f);
        CHECK(r.d.state == DRIVE_JAMMED && outputs_off(&r));
    }
}

static void test_stop_button(void)
{
    robot_t r;
    robot_driving(&r);
    r.supply = 0;
    run(&r, 0.05f);
    CHECK(r.d.state == DRIVE_NO_SUPPLY && outputs_off(&r));
    run(&r, 5);

    // START, while the computer never stopped asking for speed.
    r.supply = 12;
    r.peak_output = 0;
    float start = r.position[0];
    run(&r, 10);
    CHECK(r.d.state == DRIVE_WAIT_FOR_ZERO);
    CHECK(r.peak_output == 0 && r.position[0] == start);

    // It drives again after asking for zero, and starts gently.
    r.linear = 0;
    run(&r, 0.1f);
    CHECK(r.d.state == DRIVE_READY);
    r.linear = 0.2f;
    run(&r, 0.1f);
    CHECK(r.peak_output < 0.35f);
    run(&r, 2);
    CHECK(fabsf(r.speed[0] - 0.2f) < 0.01f);

    // A program that went quiet is fine too.
    r.supply = 0;
    r.sending = false;
    run(&r, 1);
    r.supply = 12;
    run(&r, 1);
    CHECK(r.d.state == DRIVE_READY && outputs_off(&r));
}

static void test_supply_flicker(void)
{
    robot_t r;
    robot_init(&r);
    r.supply = 0;
    r.sending = true;
    for (int i = 0; i < 500; i++) {  // contact bounce never counts as START
        r.supply = (i / 10) % 2 ? 12 : 0;
        step(&r);
        CHECK(outputs_off(&r));
    }
    CHECK(r.d.state == DRIVE_NO_SUPPLY);
}

static void test_battery(void)
{
    robot_t r;
    robot_driving(&r);
    CHECK(!r.d.battery_low);
    r.battery = r.supply = 10.7f;
    run(&r, 2);
    CHECK(!r.d.battery_low);  // a short dip is ignored
    run(&r, 4);
    CHECK(r.d.battery_low && r.d.state == DRIVE_READY);
    r.battery = r.supply = 10.3f;
    run(&r, 6);
    CHECK(r.d.state == DRIVE_BATTERY_EMPTY && outputs_off(&r));

    r.battery = r.supply = 11.5f;  // recovers without load, but stays off
    r.linear = 0;
    run(&r, 2);
    r.linear = 0.2f;
    run(&r, 5);
    r.supply = 0;
    run(&r, 1);
    r.supply = 11.5f;
    run(&r, 5);
    CHECK(r.d.state == DRIVE_BATTERY_EMPTY && outputs_off(&r));
}

static void test_broken_measuring_wires(void)
{
    const float readings[] = {0, 3, 18};
    for (int i = 0; i < 3; i++) {
        robot_t r;
        robot_driving(&r);
        r.battery = readings[i];
        run(&r, 0.05f);
        CHECK(outputs_off(&r));
        run(&r, 10);  // must not tell the computer to shut down
        CHECK(r.d.state == DRIVE_BATTERY_UNREADABLE && outputs_off(&r));

        robot_driving(&r);
        r.supply = readings[i];
        run(&r, 0.05f);
        CHECK(r.d.state == DRIVE_NO_SUPPLY && outputs_off(&r));
    }
}

// A signal wire comes off at the motor driver, and that input reads as on.
static void test_loose_driver_wire(void)
{
    for (int wheel = 0; wheel < 2; wheel++) {
        for (int input = 1; input <= 2; input++) {
            robot_t r;
            robot_init(&r);             // standing still, no commands
            run(&r, 1.5f);
            r.loose_high[wheel] = input;
            run(&r, 0.3f);
            CHECK(fabsf(r.speed[wheel]) > 0.3f);    // it really does run
            run(&r, 0.7f);
            CHECK(r.d.state == DRIVE_RUNAWAY && r.out.brake_high);
            CHECK(fabsf(r.speed[wheel]) < 0.02f);
            CHECK(fabsf(r.position[wheel]) < 0.3f);
            r.sending = true;           // commands don't release it
            r.linear = 0.2f;
            run(&r, 3);
            CHECK(r.d.state == DRIVE_RUNAWAY && fabsf(r.speed[wheel]) < 0.01f);

            r.supply = 0;               // stop button, wire repaired, START
            run(&r, 1);
            CHECK(r.d.state == DRIVE_NO_SUPPLY && !r.out.brake_high);
            r.loose_high[wheel] = 0;
            r.sending = false;
            r.supply = 12;
            run(&r, 1.5f);
            CHECK(r.d.state == DRIVE_READY);

            robot_driving(&r);          // the same while driving, either way
            r.linear = input == 1 ? 0.2f : -0.2f;
            run(&r, 3);
            r.loose_high[wheel] = input;
            run(&r, 2.5f);
            r.sending = false;
            run(&r, 1.5f);
            CHECK(r.d.state == DRIVE_RUNAWAY);
            CHECK(fabsf(r.speed[0]) < 0.02f && fabsf(r.speed[1]) < 0.02f);

            robot_init(&r);             // an empty battery must stay visible
            r.battery = 10;
            run(&r, 6);
            r.loose_high[wheel] = input;
            run(&r, 1.5f);
            CHECK(r.d.state == DRIVE_BATTERY_EMPTY && r.out.brake_high);
            CHECK(fabsf(r.speed[wheel]) < 0.02f);
        }
    }
}

static void test_no_false_runaway(void)
{
    const float speeds[] = {0.4f, -0.4f, 0.1f};
    for (int s = 0; s < 3; s++) {
        robot_t r;
        robot_driving(&r);
        r.linear = speeds[s];
        run(&r, 4);
        r.sending = false;      // commands stop at full speed
        run(&r, 2);
        CHECK(r.d.state == DRIVE_READY && !r.out.brake_high);
        r.sending = true;
        run(&r, 2);
        r.linear = 0;           // an ordinary stop
        run(&r, 2);
        CHECK(r.d.state == DRIVE_READY && !r.out.brake_high);
    }
}

static void test_counter_wraps(void)
{
    robot_t r;
    robot_init(&r);
    drive_input_t in = {.battery_v = 12, .supply_v = 12, .counts = {INT32_MAX - 5, INT32_MIN + 5}};
    drive_step(&r.d, &in, DT);
    in.counts[0] = INT32_MIN + 4;  // 10 further
    in.counts[1] = INT32_MAX - 4;  // 10 back
    drive_step(&r.d, &in, DT);
    CHECK(r.d.speed[0] > 0 && r.d.speed[0] < 0.1f);
    CHECK(r.d.speed[1] < 0 && r.d.speed[1] > -0.1f);
}

int main(void)
{
    struct { const char *name; void (*run)(void); } tests[] = {
        {"start-up: nothing moves", test_start_up},
        {"follows the speed asked for, full to low battery", test_follows_speed},
        {"turning, and the speed limit", test_turning_and_limits},
        {"acceleration limit and full reversal", test_acceleration},
        {"commands stop: off within 0.5 s", test_commands_stop},
        {"old effort is forgotten after a stop", test_forgets_old_effort},
        {"commands that aren't numbers", test_bad_numbers},
        {"jammed wheel: off within 1 s, and stays off", test_jam},
        {"jammed wheel with short commands", test_jam_with_short_commands},
        {"encoder wire broken, or encoder backward", test_encoder_faults},
        {"stop button, then START while still commanded", test_stop_button},
        {"flickering motor supply", test_supply_flicker},
        {"low and empty battery", test_battery},
        {"broken measuring wires", test_broken_measuring_wires},
        {"wire off the motor driver: wheel braked", test_loose_driver_wire},
        {"ordinary stops don't count as a runaway", test_no_false_runaway},
        {"encoder total wraps around", test_counter_wraps},
    };
    for (size_t i = 0; i < sizeof tests / sizeof *tests; i++) {
        int before = failures;
        tests[i].run();
        printf("%s  %s\n", failures == before ? "pass" : "FAIL", tests[i].name);
    }
    printf("%d checks, %d failed\n", checks, failures);
    return failures != 0;
}
