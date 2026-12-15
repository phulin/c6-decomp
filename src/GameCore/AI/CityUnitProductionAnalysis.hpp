#pragma once

#include "GameCore/AI/CityBuild.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace Simulation::YieldAnalysis {

inline bool AddUnitProduction(GameCore::AI::GameModifierAnalysis& analysis, GameCore::FixedPoint multiplier) {
    using GameCore::FixedPoint;
    using GameCore::YieldTypes;
    const auto& city = *analysis.City;
    const auto* rates = city.yields ? &*city.yields : city.m_pCityBuildAI ? city.m_pCityBuildAI->yields : nullptr;
    if (!rates) return false;
    const auto production = YieldTypes(GameCore::Definitions::GetYieldDefinitions().FindIndex("YIELD_PRODUCTION"));
    if (production == YieldTypes{-1}) return false;
    const auto amount = FixedPoint::FromRaw(rates->GetYield(int(production))) * multiplier;
    const auto income = GameCore::AI::ValueManager::NormalizeYields(amount, production, analysis.Player);
    const auto value = GameCore::AI::ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    Accumulate(analysis, value.AsInt() >> 1);
    return true;
}

} // namespace Simulation::YieldAnalysis
