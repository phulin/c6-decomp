#pragma once

#include <cstdint>

extern "C" {
int QueryPerformanceCounter(std::int64_t* counter);
int QueryPerformanceFrequency(std::int64_t* frequency);
}
