#pragma once

#include "XP2/Types.hpp"
#include "FixedPointT.hpp"

namespace GameCore::AI {

class CityPlotReservationInfo {
public:
    CityPlotReservationInfo();
    // XP2 declaration 0x1fe59f0
    GameCore::AI::CityPlotReservationInfo & operator=(GameCore::AI::CityPlotReservationInfo &&);
    // XP2 declaration 0x1ff3cc0
    CityPlotReservationInfo(GameCore::AI::CityPlotReservationInfo &&);
    // XP2 declaration 0x1ff8fe0
    GameCore::AI::CityPlotReservationInfo & operator=(const GameCore::AI::CityPlotReservationInfo &);
    // XP2 declaration 0x1ff9010
    CityPlotReservationInfo(const GameCore::AI::CityPlotReservationInfo &);
    std::uint32_t Controller;  // 0x0
    FixedPointT<8> Value;  // 0x4
    unsigned int Tag;  // 0x8
};

} // namespace GameCore::AI
