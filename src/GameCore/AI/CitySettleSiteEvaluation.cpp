#include "AutoVariableString.hpp"
#include "FixedPointT.inl"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/AI/CitySettleSiteEvaluation.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x21281e0
CitySettleSiteEvaluation::CitySettleSiteEvaluation() : Score(-1) {}

// Linux XP2 RVA 0x212d7f0
bool CitySettleSiteEvaluation::operator<(const CitySettleSiteEvaluation& other) const {
    return Score > other.Score;
}

// Linux XP2 RVA 0x211edb0
AutoVariableString CitySettleSiteEvaluation::toString() const {
    AutoVariableString text;
    text.reserve(0x18);
    text.sprintf("Plot %d,%d, Score %d", Location.x, Location.y, Score.AsInt());
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x211ed60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CitySettleSiteEvaluation & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
