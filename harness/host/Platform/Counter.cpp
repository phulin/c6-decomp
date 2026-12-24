#include "Platform/Counter.hpp"
#include "Windows/Counter.hpp"

namespace Platform {

namespace {
std::int64_t s_nFrequency;
}

// Linux Civ6 VA 0x3c448c8
timestamp_t QueryPlatformCounter() {
    std::int64_t counter;
    QueryPerformanceCounter(&counter);
    return counter;
}

// Linux Civ6 VA 0x3c448e3
double CounterDeltaToSeconds(timestamp_t start, timestamp_t end) {
    const double delta = static_cast<double>(static_cast<std::int64_t>(end - start));
    if (s_nFrequency == 0) QueryPerformanceFrequency(&s_nFrequency);
    return delta / static_cast<double>(s_nFrequency);
}

} // namespace Platform
