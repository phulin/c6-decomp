#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class AiMapChange {
public:
    // XP2 declaration 0x21d6af0
    AiMapChange();
    // XP2 declaration 0x21d6b90
    AiMapChange(GameCore::AI::AiMapChange &&);
private:
    GameCore::PlotCoord Location;  // 0x0
    int PlotIndex;  // 0x8
    GameCore::BuildingTypes AddedWonder;  // 0xc
    GameCore::DistrictTypes AddedDistrict;  // 0x10
    GameCore::ImprovementTypes AddedImprovement;  // 0x14
};

} // namespace xp2::GameCore::AI
