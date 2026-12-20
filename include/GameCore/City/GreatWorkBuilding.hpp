#pragma once

#include "Simulation/Relics/Slot.hpp"

#include <cstdint>
#include <vector>

namespace GameCore::City {

struct GreatWorkBuilding {
    // Linux XP2 RVA 0x28634f0
    GreatWorkBuilding() = default;
    GreatWorkBuilding(std::int32_t building, std::vector<Simulation::Relics::Slot> slots = {});
    GreatWorkBuilding(const GreatWorkBuilding&);
    // Linux XP2 RVA 0x2863560
    GreatWorkBuilding& operator=(const GreatWorkBuilding&) = default;
    // Linux XP2 RVA 0x2868c30
    ~GreatWorkBuilding() = default;

    std::int32_t building = -1;
    std::vector<Simulation::Relics::Slot> slots{};
};

} // namespace GameCore::City
