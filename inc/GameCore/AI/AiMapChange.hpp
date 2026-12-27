#pragma once

#include "Libraries.hpp"

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::AI {

struct AiMapChange {
    GameCore::PlotCoord Location;
    int PlotIndex;
    GameCore::BuildingTypes AddedWonder;
    GameCore::DistrictTypes AddedDistrict;
    GameCore::ImprovementTypes AddedImprovement;
    // XP2 declaration 0x21d6af0
    AiMapChange();
};

} // namespace GameCore::AI
