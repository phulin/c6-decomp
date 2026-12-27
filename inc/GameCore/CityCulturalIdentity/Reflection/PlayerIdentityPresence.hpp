#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::CityCulturalIdentity::Reflection {

struct PlayerIdentityPresence {
    GameCore::PlayerTypes ePlayer;
    GameCore::FixedPoint xIdentityTotal;
    GameCore::FixedPoint xIdentityPerTurn;
};

} // namespace GameCore::CityCulturalIdentity::Reflection
