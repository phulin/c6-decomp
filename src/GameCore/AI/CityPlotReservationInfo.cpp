#include "GameCore/AI/CityPlotReservationInfo.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fe3ee0
CityPlotReservationInfo::CityPlotReservationInfo() : Controller(UINT32_MAX), Value{}, Tag{} {}

// Linux XP2 RVA 0x1fe59f0
CityPlotReservationInfo& CityPlotReservationInfo::operator=(CityPlotReservationInfo&&) = default;

// Linux XP2 RVA 0x1ff3cc0
CityPlotReservationInfo::CityPlotReservationInfo(CityPlotReservationInfo&&) = default;

// Linux XP2 RVA 0x1ff8fe0
CityPlotReservationInfo& CityPlotReservationInfo::operator=(const CityPlotReservationInfo&) = default;

// Linux XP2 RVA 0x1ff9010
CityPlotReservationInfo::CityPlotReservationInfo(const CityPlotReservationInfo&) = default;

} // namespace GameCore::AI
