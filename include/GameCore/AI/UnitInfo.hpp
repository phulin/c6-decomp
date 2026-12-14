#pragma once

#include "GameCore/Map/IInstance.hpp"

#include "XP2/Types.hpp"

namespace GameCore::AI {

class UnitInfo {
public:
    UnitInfo(const GameCore::AI::UnitInfo &);
    UnitInfo(GameCore::AI::UnitInfo &&);
    UnitInfo();

    unsigned UnitId;  // 0x0
    int KnownDamage;  // 0x4
    GameCore::MilitaryFormationTypes MilitaryFormation;  // 0x8
    unsigned int TurnsSinceObservation;  // 0xc
    Simulation::PlotCoord Location = Simulation::PlotCoord::Default();  // 0x10
    unsigned AreaId;  // 0x18
    unsigned RegionId;  // 0x1c
};

} // namespace GameCore::AI
