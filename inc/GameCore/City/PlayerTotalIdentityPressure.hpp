#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::City {

struct PlayerTotalIdentityPressure {
    GameCore::PlayerTypes ePlayer;
    GameCore::FixedPoint xIdentityPressure;
};

} // namespace GameCore::City
