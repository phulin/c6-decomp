#pragma once

#include "XP2/Types.hpp"

namespace GameCore::AI {

class AiMapChange {
public:
    AiMapChange();
    AiMapChange(GameCore::AI::AiMapChange &&);
    GameCore::PlotCoord Location;  // 0x0
    int PlotIndex;  // 0x8
    GameCore::BuildingTypes AddedWonder;  // 0xc
    GameCore::DistrictTypes AddedDistrict;  // 0x10
    GameCore::ImprovementTypes AddedImprovement;  // 0x14
};

} // namespace GameCore::AI
