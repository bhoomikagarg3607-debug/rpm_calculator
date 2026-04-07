#include "rpm_calculator/encoder.hpp"
#include <atomic>

// volatile uint32_t tick_count = 0;
std::atomic<uint32_t> tick_count{0};

void encoder_isr()
{
    tick_count++;   // VERY FAST
}