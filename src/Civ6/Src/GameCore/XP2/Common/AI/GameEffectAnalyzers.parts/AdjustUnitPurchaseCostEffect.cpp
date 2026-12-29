#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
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
