#pragma once

#include <cstdint>

namespace Simulation::Tourism {

struct Modifier {
    std::int32_t improvement, object;
    bool wonder, religious;
    std::int32_t percent, source;
    bool operator==(const Modifier&) const = default;
};

} // namespace Simulation::Tourism
