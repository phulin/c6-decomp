#include "GameCore/AI/CityPlotReservationInfo.hpp"
#include "FixedPointT.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fe3ee0
CityPlotReservationInfo::CityPlotReservationInfo()
    : Controller(UINT32_MAX), Value(0), Tag{} {}

} // namespace GameCore::AI
