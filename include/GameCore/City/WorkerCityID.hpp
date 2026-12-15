#pragma once

#include <cstdint>

namespace Simulation {

struct WorkerCityID {
    std::int32_t owner;
    std::uint32_t id;
    bool operator==(const WorkerCityID&) const = default;
};

} // namespace Simulation
