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
#include "AutoVariableString.hpp"
namespace GameCore::AI {
inline AutoVariableString CitySettleSiteEvaluation::toString() const {
    AutoVariableString text;
    text.reserve(0x18);
    text.sprintf("Plot %d,%d, Score %d", Location.x, Location.y, Score.AsInt());
    return text;
}
}
