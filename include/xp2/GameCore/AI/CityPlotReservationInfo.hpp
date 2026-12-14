#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class CityPlotReservationInfo {
public:
    // XP2 declaration 0x1fe3ee0
    CityPlotReservationInfo();
    // XP2 declaration 0x1fe59f0
    GameCore::AI::CityPlotReservationInfo & operator=(GameCore::AI::CityPlotReservationInfo &&);
    // XP2 declaration 0x1ff3cc0
    CityPlotReservationInfo(GameCore::AI::CityPlotReservationInfo &&);
    // XP2 declaration 0x1ff8fe0
    GameCore::AI::CityPlotReservationInfo & operator=(const GameCore::AI::CityPlotReservationInfo &);
    // XP2 declaration 0x1ff9010
    CityPlotReservationInfo(const GameCore::AI::CityPlotReservationInfo &);
private:
    GameCore::IDType Controller;  // 0x0
    GameCore::FixedPoint Value;  // 0x4
    unsigned int Tag;  // 0x8
};

} // namespace xp2::GameCore::AI
