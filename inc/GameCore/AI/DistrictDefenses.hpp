#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::AI {

struct DistrictDefenses {
    GameCore::Player::ComponentID DistrictId;
    GameCore::DistrictTypes District;
    GameCore::PlotCoord Location;
    GameCore::FixedPoint GarrisonDefense;
    GameCore::FixedPoint OuterDefense;
    GameCore::FixedPoint AttackStrength;
};

} // namespace GameCore::AI
