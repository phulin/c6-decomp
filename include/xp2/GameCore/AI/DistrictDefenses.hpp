#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class DistrictDefenses {
public:
    // XP2 declaration 0x2006820
    DistrictDefenses();
    // XP2 declaration 0x20068e0
    DistrictDefenses(GameCore::AI::DistrictDefenses &&);
    // XP2 declaration 0x216fb20
    DistrictDefenses(const GameCore::AI::DistrictDefenses &);
private:
    xp2::Type<"GameCore::Player::ComponentID"> DistrictId;  // 0x0
    GameCore::DistrictTypes District;  // 0x8
    GameCore::PlotCoord Location;  // 0xc
    GameCore::FixedPoint GarrisonDefense;  // 0x14
    GameCore::FixedPoint OuterDefense;  // 0x18
    GameCore::FixedPoint AttackStrength;  // 0x1c
};

} // namespace xp2::GameCore::AI
