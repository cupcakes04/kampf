// luchs's motor controller. The control task owns the motors and all safety
// rules. The ROS task only passes messages, so it can hang or lose its
// connection without keeping the motors on.
#include <math.h>

#include "board.h"
#include "config.h"
#include "drive.h"
#include "esp_check.h"
#include "esp_task_wdt.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "ros.h"
#include "shared.h"

static portMUX_TYPE lock = portMUX_INITIALIZER_UNLOCKED;
static struct { bool fresh; float linear, angular; } command;
static telemetry_t telemetry;

void shared_send_command(float linear, float angular)
{
    taskENTER_CRITICAL(&lock);
    command.fresh = true;
    command.linear = linear;
    command.angular = angular;
    taskEXIT_CRITICAL(&lock);
}

telemetry_t shared_get_telemetry(void)
{
    taskENTER_CRITICAL(&lock);
    telemetry_t copy = telemetry;
    taskEXIT_CRITICAL(&lock);
    return copy;
}

static void control_task(void *unused)
{
    // If this loop ever stops, the chip restarts, which switches the motors off.
    ESP_ERROR_CHECK(esp_task_wdt_add(NULL));

    static drive_t drive;
    drive_init(&drive);
    int32_t last_counts[2] = {0, 0};
    double angle[2] = {0, 0};
    int64_t last_us = esp_timer_get_time();
    TickType_t wake = xTaskGetTickCount();
    while (true) {
        vTaskDelayUntil(&wake, pdMS_TO_TICKS(CONTROL_PERIOD_MS));
        int64_t now_us = esp_timer_get_time();
        float dt = (now_us - last_us) * 1e-6f;
        last_us = now_us;

        drive_input_t in;
        board_read(in.counts, &in.battery_v, &in.supply_v);
        taskENTER_CRITICAL(&lock);
        in.new_command = command.fresh;
        in.linear = command.linear;
        in.angular = command.angular;
        command.fresh = false;
        taskEXIT_CRITICAL(&lock);

        drive_output_t out = drive_step(&drive, &in, dt);
        board_set_outputs(out.output, out.brake_high);
        ESP_ERROR_CHECK(esp_task_wdt_reset());
#ifdef CONFIG_LUCHS_CRASH_TEST
        static int driven_ms;
        if (out.output[0] != 0 && (driven_ms += CONTROL_PERIOD_MS) > 3000) while (true) {}
#endif

        telemetry_t t = {
            .state = drive.state,
            .battery_low = drive.battery_low,
            .battery_v = drive.battery_v,
            .supply_v = in.supply_v,
        };
        for (int i = 0; i < 2; i++) {
            int32_t moved = (int32_t)((uint32_t)in.counts[i] - (uint32_t)last_counts[i]);
            last_counts[i] = in.counts[i];
            angle[i] += moved * (2 * M_PI / COUNTS_PER_WHEEL_TURN);
            t.angle[i] = angle[i];
            t.speed[i] = drive.speed[i] / (WHEEL_DIAMETER_M / 2);
        }
        taskENTER_CRITICAL(&lock);
        telemetry = t;
        taskEXIT_CRITICAL(&lock);
    }
}

void app_main(void)
{
    board_motors_off();
    const esp_task_wdt_config_t watchdog = {.timeout_ms = CONTROL_WATCHDOG_MS, .trigger_panic = true};
    ESP_ERROR_CHECK(esp_task_wdt_init(&watchdog));
    board_init();
    configASSERT(xTaskCreatePinnedToCore(control_task, "control", 4096, NULL, 20, NULL, 1) == pdPASS);
    configASSERT(xTaskCreatePinnedToCore(ros_task, "ros", 16384, NULL, 5, NULL, 0) == pdPASS);
}
