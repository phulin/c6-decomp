#pragma once
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
namespace GameEffects {
inline bool ImprovementReference::operator==(const GameEffects::ImprovementReference & other) const {
    return other.PlotIndex == PlotIndex && other.CityId == CityId &&
           other.eImprovement == eImprovement && other.ePlayerId == ePlayerId;
}
}
