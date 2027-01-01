#include "board.h"

#include <math.h>

#include "config.h"
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "driver/pulse_cnt.h"
#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_cali_scheme.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_attr.h"
#include "esp_check.h"
#include "esp_rom_gpio.h"
#include "hal/gpio_ll.h"
#include "soc/gpio_sig_map.h"

#define PWM_BITS LEDC_TIMER_11_BIT
#define PWM_FULL (1 << 11)
#define PWM_HZ 18000            // the MDD3A allows up to 20 kHz
#define PCNT_LIMIT 30000
#define ADC_SAMPLES 16

static DRAM_ATTR const int motor_pins[4] = {PIN_LEFT_A, PIN_LEFT_B, PIN_RIGHT_A, PIN_RIGHT_B};
static const int encoder_pins[2][2] = {{PIN_LEFT_ENC_A, PIN_LEFT_ENC_B}, {PIN_RIGHT_ENC_A, PIN_RIGHT_ENC_B}};
static const adc_channel_t adc_channels[2] = {ADC_CHANNEL_6, ADC_CHANNEL_7};  // pins 34, 35
static pcnt_unit_handle_t encoders[2];
static adc_oneshot_unit_handle_t adc;
static adc_cali_handle_t adc_cali;

// Disconnects the motor pins from the PWM and holds them low. It also runs while
// the chip is crashing, so it uses only registers, ROM functions and internal memory.
void IRAM_ATTR board_motors_off(void)
{
    for (int i = 0; i < 4; i++) {
        int pin = motor_pins[i];
        gpio_ll_set_level(&GPIO, pin, 0);
        esp_rom_gpio_connect_out_signal(pin, SIG_GPIO_OUT_IDX, false, false);
        gpio_ll_output_enable(&GPIO, pin);
        esp_rom_gpio_pad_select_gpio(pin);
    }
}

// Every crash and watchdog restart comes through here. The restart only resets the
// processor: without this, the PWM would keep the motors running until app_main().
void __real_esp_panic_handler(void *info);
void IRAM_ATTR __wrap_esp_panic_handler(void *info)
{
    board_motors_off();
    __real_esp_panic_handler(info);
}

static void init_motors(void)
{
    const ledc_timer_config_t timer = {
        .speed_mode = LEDC_HIGH_SPEED_MODE,
        .duty_resolution = PWM_BITS,
        .timer_num = LEDC_TIMER_0,
        .freq_hz = PWM_HZ,
        .clk_cfg = LEDC_USE_APB_CLK,
    };
    ESP_ERROR_CHECK(ledc_timer_config(&timer));
    for (int i = 0; i < 4; i++) {
        const ledc_channel_config_t channel = {
            .gpio_num = motor_pins[i],
            .speed_mode = LEDC_HIGH_SPEED_MODE,
            .channel = (ledc_channel_t)i,
            .timer_sel = LEDC_TIMER_0,
            .duty = 0,
        };
        ESP_ERROR_CHECK(ledc_channel_config(&channel));
    }
}

static pcnt_unit_handle_t init_encoder(int pin_a, int pin_b)
{
    pcnt_unit_handle_t unit;
    const pcnt_unit_config_t unit_config = {
        .low_limit = -PCNT_LIMIT,
        .high_limit = PCNT_LIMIT,
        .flags.accum_count = true,
    };
    ESP_ERROR_CHECK(pcnt_new_unit(&unit_config, &unit));
    const pcnt_glitch_filter_config_t filter = {.max_glitch_ns = 5000};
    ESP_ERROR_CHECK(pcnt_unit_set_glitch_filter(unit, &filter));

    // Count all four edges of the two signals.
    pcnt_channel_handle_t a, b;
    const pcnt_chan_config_t a_config = {.edge_gpio_num = pin_a, .level_gpio_num = pin_b};
    const pcnt_chan_config_t b_config = {.edge_gpio_num = pin_b, .level_gpio_num = pin_a};
    ESP_ERROR_CHECK(pcnt_new_channel(unit, &a_config, &a));
    ESP_ERROR_CHECK(pcnt_new_channel(unit, &b_config, &b));
    ESP_ERROR_CHECK(pcnt_channel_set_edge_action(a, PCNT_CHANNEL_EDGE_ACTION_DECREASE, PCNT_CHANNEL_EDGE_ACTION_INCREASE));
    ESP_ERROR_CHECK(pcnt_channel_set_level_action(a, PCNT_CHANNEL_LEVEL_ACTION_KEEP, PCNT_CHANNEL_LEVEL_ACTION_INVERSE));
    ESP_ERROR_CHECK(pcnt_channel_set_edge_action(b, PCNT_CHANNEL_EDGE_ACTION_INCREASE, PCNT_CHANNEL_EDGE_ACTION_DECREASE));
    ESP_ERROR_CHECK(pcnt_channel_set_level_action(b, PCNT_CHANNEL_LEVEL_ACTION_KEEP, PCNT_CHANNEL_LEVEL_ACTION_INVERSE));

    // The hardware counter is 16-bit. The driver adds up its overflows at these points.
    ESP_ERROR_CHECK(pcnt_unit_add_watch_point(unit, -PCNT_LIMIT));
    ESP_ERROR_CHECK(pcnt_unit_add_watch_point(unit, PCNT_LIMIT));
    ESP_ERROR_CHECK(pcnt_unit_enable(unit));
    ESP_ERROR_CHECK(pcnt_unit_clear_count(unit));
    ESP_ERROR_CHECK(pcnt_unit_start(unit));
    return unit;
}

static void init_adc(void)
{
    const adc_oneshot_unit_init_cfg_t unit = {.unit_id = ADC_UNIT_1};
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&unit, &adc));
    const adc_oneshot_chan_cfg_t channel = {.atten = ADC_ATTEN_DB_12, .bitwidth = ADC_BITWIDTH_12};
    for (int i = 0; i < 2; i++) ESP_ERROR_CHECK(adc_oneshot_config_channel(adc, adc_channels[i], &channel));
    const adc_cali_line_fitting_config_t cali = {
        .unit_id = ADC_UNIT_1,
        .atten = ADC_ATTEN_DB_12,
        .bitwidth = ADC_BITWIDTH_12,
        .default_vref = 1100,  // only used by chips without factory calibration
    };
    ESP_ERROR_CHECK(adc_cali_create_scheme_line_fitting(&cali, &adc_cali));
}

void board_init(void)
{
    init_motors();
    for (int i = 0; i < 2; i++) encoders[i] = init_encoder(encoder_pins[i][0], encoder_pins[i][1]);
    init_adc();
}

void board_set_outputs(const float output[2], bool brake_high)
{
    for (int i = 0; i < 2; i++) {
        uint32_t duty = (uint32_t)lroundf(fminf(fabsf(output[i]), 1.0f) * PWM_FULL);
        ledc_channel_t a = (ledc_channel_t)(2 * i), b = (ledc_channel_t)(2 * i + 1);
        ESP_ERROR_CHECK(ledc_set_duty(LEDC_HIGH_SPEED_MODE, a, brake_high ? PWM_FULL : output[i] > 0 ? duty : 0));
        ESP_ERROR_CHECK(ledc_set_duty(LEDC_HIGH_SPEED_MODE, b, brake_high ? PWM_FULL : output[i] < 0 ? duty : 0));
        ESP_ERROR_CHECK(ledc_update_duty(LEDC_HIGH_SPEED_MODE, a));
        ESP_ERROR_CHECK(ledc_update_duty(LEDC_HIGH_SPEED_MODE, b));
    }
}

static float read_volts(adc_channel_t channel, float scale)
{
    int sum = 0;
    for (int i = 0; i < ADC_SAMPLES; i++) {
        int raw;
        ESP_ERROR_CHECK(adc_oneshot_read(adc, channel, &raw));
        sum += raw;
    }
    int millivolts;
    ESP_ERROR_CHECK(adc_cali_raw_to_voltage(adc_cali, sum / ADC_SAMPLES, &millivolts));
    return millivolts * 0.001f * scale;
}

void board_read(int32_t counts[2], float *battery_v, float *supply_v)
{
    static const int sign[2] = {LEFT_ENC_REVERSED ? -1 : 1, RIGHT_ENC_REVERSED ? -1 : 1};
    for (int i = 0; i < 2; i++) {
        int count;
        ESP_ERROR_CHECK(pcnt_unit_get_count(encoders[i], &count));
        counts[i] = sign[i] * count;
    }
    *battery_v = read_volts(adc_channels[0], BATTERY_SCALE);
    *supply_v = read_volts(adc_channels[1], SUPPLY_SCALE);
}
