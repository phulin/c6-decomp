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

void Accumulate(GameCore::AI::GameModifierAnalysis& analysis, int bonus);

// Unlike DiscountTimedIncomeStream, equal endpoints cancel.
void AddIncome(GameCore::AI::GameModifierAnalysis& analysis, GameCore::FixedPoint income);

void AddStream(GameCore::AI::GameModifierAnalysis& analysis, GameCore::FixedPoint amount,
                      GameCore::YieldTypes yield, const GameCore::Player::Instance* player = nullptr);

} // namespace Simulation::YieldAnalysis
