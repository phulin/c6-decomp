#pragma once

#include "Libraries.hpp"

#include "GameCore/IDType.hpp"
#include "GameCore/MilitaryFormationTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "uint.hpp"

namespace GameCore::AI {

struct UnitInfo {
    GameCore::IDType UnitId;
    int KnownDamage;
    GameCore::MilitaryFormationTypes MilitaryFormation;
    uint TurnsSinceObservation;
    GameCore::PlotCoord Location;
    GameCore::IDType AreaId;
    GameCore::IDType RegionId;
};

} // namespace GameCore::AI
