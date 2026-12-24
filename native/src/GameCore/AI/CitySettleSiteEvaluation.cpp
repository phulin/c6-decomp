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

} // namespace GameCore::AI
