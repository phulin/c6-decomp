#pragma once

#include <cstdint>

namespace Simulation::Relics {

struct Slot {
    std::int32_t type, work = -1; // Index into the game list, distinct from GreatWork::type.
    bool operator==(const Slot&) const = default;
};

} // namespace Simulation::Relics
