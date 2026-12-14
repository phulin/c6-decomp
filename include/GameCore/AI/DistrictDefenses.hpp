#pragma once

#include "GameCore/Map/IInstance.hpp"
#include "FixedPointT.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"

namespace GameCore::AI {

class DistrictDefenses {
public:
    DistrictDefenses();
    // XP2 declaration 0x20068e0
    DistrictDefenses(GameCore::AI::DistrictDefenses &&);
    DistrictDefenses(const GameCore::AI::DistrictDefenses &);

    GameCore::Player::ComponentID DistrictId;  // 0x0
    GameCore::DistrictTypes District{-1};  // 0x8
    Simulation::PlotCoord Location = Simulation::PlotCoord::Default();  // 0xc
    FixedPointT<8> GarrisonDefense;  // 0x14
    FixedPointT<8> OuterDefense;  // 0x18
    FixedPointT<8> AttackStrength;  // 0x1c
};

} // namespace GameCore::AI
