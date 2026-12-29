#include "CivTech/Libs/Platform/Common/Platform_Time.h"

// A deterministic host clock for native tests, in ticks of 1/1024 second.
namespace Platform {

timestamp_t counter = 0;
timestamp_t QueryPlatformCounter() { return counter; }
double CounterDeltaToSeconds(timestamp_t start, timestamp_t end) {
    return static_cast<double>(end - start) / 1024.0;
}

} // namespace Platform
