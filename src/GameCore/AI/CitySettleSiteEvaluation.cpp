#include "AutoVariableString.hpp"
#include "FixedPointT.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/AI/CitySettleSiteEvaluation.hpp"
#include "au/GameCore/AI/CitySettleSiteEvaluation.cpp.h"

namespace GameCore::AI {







} // namespace GameCore::AI

// Linux XP2 RVA 0x211ed60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CitySettleSiteEvaluation & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
