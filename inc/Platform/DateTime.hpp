#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace Platform {

struct DateTime {
    uint Year;
    uint Month;
    uint Day;
    uint Hour;
    uint Minute;
    uint Second;
};

} // namespace Platform
