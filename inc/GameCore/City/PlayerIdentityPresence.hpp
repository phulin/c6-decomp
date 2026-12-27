#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::City {

struct PlayerIdentityPresence {
    GameCore::PlayerTypes ePlayer;
    GameCore::FixedPoint xIdentityTotal;
    bool bRejectedCity;
    // XP2 declaration 0x28793f0
    AutoVariableString toString() const;
};

} // namespace GameCore::City
