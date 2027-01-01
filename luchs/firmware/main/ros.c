// Talks to ROS 2 through the micro-ROS agent on the Raspberry Pi, over the USB cable.
#include "ros.h"

#include <math.h>

#include "config.h"
#include "driver/uart.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "shared.h"

#include <geometry_msgs/msg/twist.h>
#include <rcl/rcl.h>
#include <rclc/executor.h>
#include <rclc/rclc.h>
#include <rmw_microros/rmw_microros.h>
#include <sensor_msgs/msg/battery_state.h>
#include <sensor_msgs/msg/joint_state.h>
#include <std_msgs/msg/string.h>
#include <uxr/client/transport.h>

#define PORT UART_NUM_0
#define WHEELS_PERIOD_MS 20
#define STATUS_PERIOD_MS 200
#define BATTERY_PERIOD_MS 1000
#define PING_PERIOD_MS 1000
#define REPLY_TIMEOUT_MS 30

static rcl_allocator_t allocator;  // rclc keeps a pointer to it, so it has to outlive connect()
static rclc_support_t support;
static rcl_node_t node;
static rcl_publisher_t wheels_pub, battery_pub, status_pub;
static rcl_subscription_t command_sub;
static rclc_executor_t executor;
static geometry_msgs__msg__Twist command_msg;

static bool serial_open(struct uxrCustomTransport *t)
{
    (void)t;
    const uart_config_t config = {
        .baud_rate = UART_BAUD,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
    };
    return uart_param_config(PORT, &config) == ESP_OK &&
           uart_set_pin(PORT, 1, 3, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE) == ESP_OK &&
           uart_driver_install(PORT, 2048, 0, 0, NULL, 0) == ESP_OK;
}

static bool serial_close(struct uxrCustomTransport *t)
{
    (void)t;
    return uart_driver_delete(PORT) == ESP_OK;
}

static size_t serial_write(struct uxrCustomTransport *t, const uint8_t *data, size_t size, uint8_t *error)
{
    (void)t;
    int sent = uart_write_bytes(PORT, data, size);
    *error = sent < 0;
    return sent < 0 ? 0 : sent;
}

static size_t serial_read(struct uxrCustomTransport *t, uint8_t *data, size_t size, int timeout, uint8_t *error)
{
    (void)t;
    int got = uart_read_bytes(PORT, data, size, pdMS_TO_TICKS(timeout));
    *error = got < 0;
    return got < 0 ? 0 : got;
}

static void on_command(const void *msg)
{
    const geometry_msgs__msg__Twist *twist = msg;
    shared_send_command((float)twist->linear.x, (float)twist->angular.z);
}

static rosidl_runtime_c__String text(const char *s)
{
    size_t length = strlen(s);
    return (rosidl_runtime_c__String){.data = (char *)s, .size = length, .capacity = length + 1};
}

static void publish_wheels(const telemetry_t *t)
{
    static rosidl_runtime_c__String names[2];
    static sensor_msgs__msg__JointState msg;
    names[0] = text("left_wheel_joint");
    names[1] = text("right_wheel_joint");
    int64_t now = rmw_uros_epoch_nanos();
    msg.header.stamp.sec = now / 1000000000;
    msg.header.stamp.nanosec = now % 1000000000;
    msg.name.data = names;
    msg.name.size = msg.name.capacity = 2;
    msg.position.data = (double *)t->angle;
    msg.position.size = msg.position.capacity = 2;
    msg.velocity.data = (double *)t->speed;
    msg.velocity.size = msg.velocity.capacity = 2;
    (void)!rcl_publish(&wheels_pub, &msg, NULL);
}

static void publish_battery(const telemetry_t *t)
{
    sensor_msgs__msg__BatteryState battery = {
        .voltage = t->battery_v,
        .temperature = NAN,
        .current = NAN,
        .charge = NAN,
        .capacity = NAN,
        .design_capacity = NAN,
        .percentage = NAN,
        .power_supply_technology = sensor_msgs__msg__BatteryState__POWER_SUPPLY_TECHNOLOGY_LION,
        .present = t->battery_v >= PLAUSIBLE_MIN_V,
    };
    (void)!rcl_publish(&battery_pub, &battery, NULL);
}

static void publish_status(const telemetry_t *t)
{
    char line[48];
    snprintf(line, sizeof line, "%s%s", drive_state_name(t->state), t->battery_low ? " BATTERY_LOW" : "");
    std_msgs__msg__String status = {.data = text(line)};
    (void)!rcl_publish(&status_pub, &status, NULL);
}

#define TRY(x) do { if ((x) != RCL_RET_OK) return false; } while (0)

static bool connect(void)
{
    allocator = rcl_get_default_allocator();
    TRY(rclc_support_init(&support, 0, NULL, &allocator));
    TRY(rclc_node_init_default(&node, "luchs_base", "", &support));
    TRY(rclc_publisher_init_best_effort(&wheels_pub, &node,
        ROSIDL_GET_MSG_TYPE_SUPPORT(sensor_msgs, msg, JointState), "joint_states"));
    TRY(rclc_publisher_init_default(&battery_pub, &node,
        ROSIDL_GET_MSG_TYPE_SUPPORT(sensor_msgs, msg, BatteryState), "battery_state"));
    TRY(rclc_publisher_init_default(&status_pub, &node,
        ROSIDL_GET_MSG_TYPE_SUPPORT(std_msgs, msg, String), "base_status"));
    // These two wait for the agent's reply. Keep that short, or commands arrive late.
    (void)!rmw_uros_set_publisher_session_timeout(rcl_publisher_get_rmw_handle(&battery_pub), REPLY_TIMEOUT_MS);
    (void)!rmw_uros_set_publisher_session_timeout(rcl_publisher_get_rmw_handle(&status_pub), REPLY_TIMEOUT_MS);
    TRY(rclc_subscription_init_best_effort(&command_sub, &node,
        ROSIDL_GET_MSG_TYPE_SUPPORT(geometry_msgs, msg, Twist), "cmd_vel"));
    TRY(rclc_executor_init(&executor, &support.context, 1, &allocator));
    TRY(rclc_executor_add_subscription(&executor, &command_sub, &command_msg, on_command, ON_NEW_DATA));
    (void)!rmw_uros_sync_session(200);
    return true;
}

static void disconnect(void)
{
    // The agent may be gone, so don't wait for it to confirm anything.
    rmw_context_t *context = rcl_context_get_rmw_context(&support.context);
    if (context) (void)!rmw_uros_set_context_entity_destroy_session_timeout(context, 0);
    (void)!rclc_executor_fini(&executor);
    (void)!rcl_subscription_fini(&command_sub, &node);
    (void)!rcl_publisher_fini(&status_pub, &node);
    (void)!rcl_publisher_fini(&battery_pub, &node);
    (void)!rcl_publisher_fini(&wheels_pub, &node);
    (void)!rcl_node_fini(&node);
    (void)!rclc_support_fini(&support);
}

static void reset_entities(void)
{
    support = (rclc_support_t){0};
    node = rcl_get_zero_initialized_node();
    wheels_pub = battery_pub = status_pub = rcl_get_zero_initialized_publisher();
    command_sub = rcl_get_zero_initialized_subscription();
    executor = rclc_executor_get_zero_initialized_executor();
}

static bool due(int64_t *last_ms, int period_ms)
{
    int64_t now = esp_timer_get_time() / 1000;
    if (now - *last_ms < period_ms) return false;
    // Keep to the schedule, unless it has fallen far behind.
    *last_ms = now - *last_ms < 4 * period_ms ? *last_ms + period_ms : now;
    return true;
}

void ros_task(void *unused)
{
    (void)unused;
    (void)!rmw_uros_set_custom_transport(true, NULL, serial_open, serial_close, serial_write, serial_read);
    while (true) {
        if (rmw_uros_ping_agent(200, 1) != RMW_RET_OK) {
            vTaskDelay(pdMS_TO_TICKS(300));
            continue;
        }
        reset_entities();
        if (connect()) {
            int64_t wheels_ms = 0, status_ms = 0, battery_ms = 0, ping_ms = esp_timer_get_time() / 1000;
            while (true) {
                (void)!rclc_executor_spin_some(&executor, RCL_MS_TO_NS(5));
                telemetry_t t = shared_get_telemetry();
                if (due(&wheels_ms, WHEELS_PERIOD_MS)) publish_wheels(&t);
                // One per turn of the loop, since each waits for a reply.
                if (due(&status_ms, STATUS_PERIOD_MS)) publish_status(&t);
                else if (due(&battery_ms, BATTERY_PERIOD_MS)) publish_battery(&t);
                if (due(&ping_ms, PING_PERIOD_MS) && rmw_uros_ping_agent(100, 3) != RMW_RET_OK) break;
                vTaskDelay(1);
            }
        }
        disconnect();
    }
}
