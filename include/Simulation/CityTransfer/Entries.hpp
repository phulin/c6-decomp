#pragma once

#include "GameCore/City/Buildings.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "Simulation/CityTransfer/Types.hpp"
#include "Simulation/CityYieldEffects.hpp"

#include <vector>

namespace Simulation::CityTransfer {

// Ownership changes snapshot coordinates and component identities before erasing the source.
struct DistrictEntry {
    PlotCoord location;
    Int type = -1;
    bool complete = false, pillaged = false;
    Int garrison = 0, outer = 0, cost = 0;
    GameCore::Player::ComponentID id;
    DistrictEntry();
    DistrictEntry(DistrictEntry&&) noexcept;
};

// The temporary copy has separate, initially empty yield vectors. It outlives
// the old city and does not retain references to its live slot manager.
struct BuildingEntry {
    GameCore::City::Buildings buildings;
    std::vector<BuildingAdjustment> modifiers{}, adjustments{};

    BuildingEntry(GameCore::City::Instance&, const Relics::Buildings&);
};

struct ImprovementEntry {
    PlotCoord location;
    Int type = -1;
    GameCore::Player::ComponentID id;
    bool pillaged = false;
    ImprovementEntry();
    ImprovementEntry(ImprovementEntry&&) noexcept;
    ImprovementEntry& operator=(ImprovementEntry&&) noexcept;
};

} // namespace Simulation::CityTransfer
