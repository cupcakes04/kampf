// The hardware: motor outputs, encoders and voltage measuring.
#pragma once
#include <stdbool.h>
#include <stdint.h>

void board_motors_off(void);    // call first, before anything else
void board_init(void);
void board_set_outputs(const float output[2], bool brake_high);
void board_read(int32_t counts[2], float *battery_v, float *supply_v);
