
#ifndef ENCODER_HPP
#define ENCODER_HPP

#include <stdint.h>

extern volatile uint32_t tick_count;

void encoder_isr();

#endif