
#ifndef ENCODER_HPP
#define ENCODER_HPP

#include <atomic>

// extern volatile uint32_t tick_count;
extern std::atomic<uint32_t> tick_count;

void encoder_isr();

#endif
