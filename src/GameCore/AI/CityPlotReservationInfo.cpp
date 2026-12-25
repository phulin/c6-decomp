#include "AutoVariableString.hpp"
#include "GameCore/AI/CityPlotReservationInfo.hpp"
#include "FixedPointT.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fe3ee0
CityPlotReservationInfo::CityPlotReservationInfo()
    : Controller(UINT32_MAX), Value(0), Tag{} {}

} // namespace GameCore::AI

// Linux XP2 RVA 0x1fd3b60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CityPlotReservationInfo & readFrom) {
    saveTo.reserve(saveTo.size() + 64);
    saveTo.append_sprintf("Control %d Value %3.1f, Tag %d", readFrom.Controller, readFrom.Value.AsFloat(), readFrom.Tag);
    return saveTo;
}
