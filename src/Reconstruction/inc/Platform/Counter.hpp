#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Common/Platform_Time.h"

#include "CivTech/Libs/Platform/Common/Platform_Time.h"

namespace Platform {

// Host calls from SimpleTimer at XP2 0x1fc9534 and 0x1fc956f.
timestamp_t QueryPlatformCounter();
double CounterDeltaToSeconds(timestamp_t start, timestamp_t end);

} // namespace Platform
