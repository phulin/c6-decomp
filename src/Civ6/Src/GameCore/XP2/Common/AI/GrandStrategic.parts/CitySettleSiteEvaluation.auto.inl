#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
namespace GameCore::AI {
inline CitySettleSiteEvaluation::CitySettleSiteEvaluation() : Score(-1) {}
}
namespace GameCore::AI {
inline bool CitySettleSiteEvaluation::operator<(const CitySettleSiteEvaluation& other) const {
    return Score > other.Score;
}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
