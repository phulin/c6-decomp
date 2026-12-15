#include "Simulation/YieldAnalysis.hpp"

namespace Simulation::YieldAnalysis {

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
