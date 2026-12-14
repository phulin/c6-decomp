#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class UnitInfo {
public:
    // XP2 declaration 0x20045b0
    UnitInfo(const GameCore::AI::UnitInfo &);
    // XP2 declaration 0x2005c20
    UnitInfo(GameCore::AI::UnitInfo &&);
    // XP2 declaration 0x2007160
    UnitInfo();
private:
    GameCore::IDType UnitId;  // 0x0
    int KnownDamage;  // 0x4
    GameCore::MilitaryFormationTypes MilitaryFormation;  // 0x8
    unsigned int TurnsSinceObservation;  // 0xc
    GameCore::PlotCoord Location;  // 0x10
    GameCore::IDType AreaId;  // 0x18
    GameCore::IDType RegionId;  // 0x1c
};

} // namespace xp2::GameCore::AI
