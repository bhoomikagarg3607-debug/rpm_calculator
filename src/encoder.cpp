#include "rpm_calculator/encoder.hpp"

volatile uint32_t tick_count = 0;

void encoder_isr()
{
    tick_count++;   // VERY FAST
}