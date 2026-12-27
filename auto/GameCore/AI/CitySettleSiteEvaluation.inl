#pragma once
#include "GameCore/AI/CitySettleSiteEvaluation.hpp"
namespace GameCore::AI {
inline CitySettleSiteEvaluation::CitySettleSiteEvaluation() : Score(-1) {}
}
namespace GameCore::AI {
inline bool CitySettleSiteEvaluation::operator<(const CitySettleSiteEvaluation& other) const {
    return Score > other.Score;
}
}
