#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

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

namespace GameCore::AI { struct AiMapChange; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI {

using AiMapChanges = ::Types::Vector<GameCore::AI::AiMapChange, ::Types::LinearAlloc::Default<1, 0> >;

inline AiMapChange::AiMapChange()
    : PlotIndex(-1),
      AddedWonder(GameCore::BuildingTypes::NO_BUILDING),
      AddedDistrict(GameCore::DistrictTypes::NO_DISTRICT),
      AddedImprovement(GameCore::ImprovementTypes::NO_IMPROVEMENT) {}
}
