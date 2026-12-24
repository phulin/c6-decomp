#include "Windows/Counter.hpp"

extern "C" {
std::uint64_t SDL_GetPerformanceCounter();
std::uint64_t SDL_GetPerformanceFrequency();

// Linux Civ6 VA 0x2d8b7e6
int QueryPerformanceCounter(std::int64_t* counter) {
    *counter = SDL_GetPerformanceCounter();
    return 1;
}

// Linux Civ6 VA 0x2d8b7f9
int QueryPerformanceFrequency(std::int64_t* frequency) {
    *frequency = SDL_GetPerformanceFrequency();
    return 1;
}
}
