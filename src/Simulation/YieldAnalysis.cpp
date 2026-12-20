#include "GameCore/AI/CityUnitProductionAnalysis.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace Simulation::YieldAnalysis {

bool AddUnitProduction(GameCore::AI::GameModifierAnalysis& analysis, GameCore::FixedPoint multiplier) {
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

void Accumulate(GameCore::AI::GameModifierAnalysis& analysis, int bonus) {
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(bonus));
}

void AddIncome(GameCore::AI::GameModifierAnalysis& analysis, GameCore::FixedPoint income) {
    using GameCore::AI::ValueManager;
    const GameCore::FixedPoint rate{analysis.DiscountRate};
    const auto end = ValueManager::DiscountIncomeStream(income, rate, analysis.TimeHorizon);
    const auto start = ValueManager::DiscountIncomeStream(income, rate, analysis.StartTurn);
    Accumulate(analysis, (end - start).AsInt());
}

void AddStream(GameCore::AI::GameModifierAnalysis& analysis, GameCore::FixedPoint amount,
                      GameCore::YieldTypes yield, const GameCore::Player::Instance* player) {
    AddIncome(analysis, GameCore::AI::ValueManager::NormalizeYields(amount, yield, player));
}

} // namespace Simulation::YieldAnalysis
