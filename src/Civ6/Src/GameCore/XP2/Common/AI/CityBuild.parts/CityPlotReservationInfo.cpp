#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "au/GameCore/AI/CityPlotReservationInfo.cpp.h"

namespace GameCore::AI {

} // namespace GameCore::AI

// Linux XP2 RVA 0x1fd3b60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CityPlotReservationInfo & readFrom) {
    saveTo.reserve(saveTo.size() + 64);
    saveTo.append_sprintf("Control %d Value %3.1f, Tag %d", readFrom.Controller, readFrom.Value.AsFloat(), readFrom.Tag);
    return saveTo;
}
