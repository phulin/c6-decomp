#pragma once

#include "XP2/Types.hpp"
#include "FixedPointT.hpp"

namespace GameCore::AI {

class CityPlotReservationInfo {
public:
    CityPlotReservationInfo();
    GameCore::AI::CityPlotReservationInfo & operator=(GameCore::AI::CityPlotReservationInfo &&);
    CityPlotReservationInfo(GameCore::AI::CityPlotReservationInfo &&);
    GameCore::AI::CityPlotReservationInfo & operator=(const GameCore::AI::CityPlotReservationInfo &);
    CityPlotReservationInfo(const GameCore::AI::CityPlotReservationInfo &);
    std::uint32_t Controller;  // 0x0
    FixedPointT<8> Value;  // 0x4
    unsigned int Tag;  // 0x8
};

} // namespace GameCore::AI
