#pragma once
#include "GameEffects/ImprovementReference.hpp"
namespace GameEffects {
inline bool ImprovementReference::operator==(const GameEffects::ImprovementReference & other) const {
    return other.PlotIndex == PlotIndex && other.CityId == CityId &&
           other.eImprovement == eImprovement && other.ePlayerId == ePlayerId;
}
}
