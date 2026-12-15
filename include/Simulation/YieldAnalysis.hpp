#pragma once

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <memory>

namespace Simulation::YieldAnalysis {

template<class Data>
Data* InitializeAmount(const GameEffects::ArgumentList& arguments, int Data::*amountField) {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = GameCore::FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<Data>();
    data.get()->*amountField = amount;
    return data.release();
}

template<class Data>
Data* Initialize(const GameEffects::ArgumentList& arguments, int Data::*amountField,
                 GameCore::YieldTypes Data::*yieldField = &Data::m_yield) {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = GameCore::FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    auto data = std::make_unique<Data>();
    data.get()->*amountField = amount;
    data.get()->*yieldField = static_cast<GameCore::YieldTypes>(yield);
    return data.release();
}

inline void Accumulate(GameCore::AI::GameModifierAnalysis& analysis, int bonus) {
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(bonus));
}

// Unlike DiscountTimedIncomeStream, equal endpoints cancel.
inline void AddIncome(GameCore::AI::GameModifierAnalysis& analysis, GameCore::FixedPoint income) {
    using GameCore::AI::ValueManager;
    const GameCore::FixedPoint rate{analysis.DiscountRate};
    const auto end = ValueManager::DiscountIncomeStream(income, rate, analysis.TimeHorizon);
    const auto start = ValueManager::DiscountIncomeStream(income, rate, analysis.StartTurn);
    Accumulate(analysis, (end - start).AsInt());
}

inline void AddStream(GameCore::AI::GameModifierAnalysis& analysis, GameCore::FixedPoint amount,
                      GameCore::YieldTypes yield, const GameCore::Player::Instance* player = nullptr) {
    AddIncome(analysis, GameCore::AI::ValueManager::NormalizeYields(amount, yield, player));
}

} // namespace Simulation::YieldAnalysis
