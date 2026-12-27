#include "GameCore/Player/ComponentIDAccess.inl"
#include "AutoVariable/ToString.inl"
#include "FixedPointT.inl"
#include "GameCore/AI/EspionageCityAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Player/CityID.hpp"
#include "au/GameCore/AI/EspionageCityAnalysis.cpp.h"

namespace GameCore::AI {





} // namespace GameCore::AI

namespace GameCore::AI {





} // namespace GameCore::AI

// Linux XP2 RVA 0x20affa0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::EspionageCityAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
