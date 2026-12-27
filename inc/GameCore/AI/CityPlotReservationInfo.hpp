#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/IDType.hpp"
#include "uint.hpp"

namespace GameCore::AI {

struct CityPlotReservationInfo {
    GameCore::IDType Controller;
    GameCore::FixedPoint Value;
    uint Tag;
    // XP2 declaration 0x1fe3ee0
    CityPlotReservationInfo();
};

} // namespace GameCore::AI
