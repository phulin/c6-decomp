#pragma once
#include "GameCore/AI/CityPlotReservationInfo.hpp"
namespace GameCore::AI {
inline CityPlotReservationInfo::CityPlotReservationInfo()
    : Controller(UINT32_MAX), Value(0), Tag{} {}
}
