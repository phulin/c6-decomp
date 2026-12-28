#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustUnitPurchaseCostEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustUnitPurchaseCostEffect.cpp.h"

namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::AI {

// Linux XP2 RVA 0x20cf820
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitPurchaseCostEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    UnitPurchaseData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            2247, 0x33, 0) UnitPurchaseData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20cf910
bool AdjustUnitPurchaseCostEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;

    const auto* data = static_cast<const UnitPurchaseData*>(baseData);
    FixedPoint expectedValue{0};
    const FixedPoint halfTreasury =
        analysis.Player->GetTreasury().GetGoldBalance() * FixedPoint{0.25f};
    const FixedPoint halfIncome =
        analysis.Player->GetTreasury().GetGoldYield() * FixedPoint{0.25f};

    expectedValue += ValueManager::DiscountFixedAmount(
        ValueManager::NormalizeYields(
            halfTreasury * FixedPoint{data->m_amount}, YIELD_GOLD, analysis.Player),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    expectedValue += ValueManager::DiscountTimedIncomeStream(
        ValueManager::NormalizeYields(
            halfIncome * FixedPoint{data->m_amount}, YIELD_GOLD, analysis.Player),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += expectedValue.AsInt();
    return true;
}

} // namespace GameCore::AI
