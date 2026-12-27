#include "GameCore/Player/ComponentIDAccess.inl"
#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/AI/CityReligionAnalysis.hpp"
#include "au/GameCore/AI/CityReligionAnalysis.cpp.h"

namespace GameCore::AI {



} // namespace GameCore::AI

// Linux XP2 RVA 0x2171ff0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CityReligionAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
