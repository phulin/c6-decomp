#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustBuildingPurchaseCostEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20be480
GameEffectAnalysis::AnalysisData* AdjustBuildingPurchaseCostEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    BuildingPurchaseData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {

        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4299, 0x33, 0) BuildingPurchaseData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20be570
bool AdjustBuildingPurchaseCostEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData && analysis.Player) return false;
    if (!analysis.City || !analysis.Player) return true;

    const auto* data = static_cast<const BuildingPurchaseData*>(baseData);
    FixedPoint expectedValue{0};
    const auto halfTreasury = analysis.Player->GetTreasury().GetGoldBalance() * FixedPoint{0.25f};
    const auto halfIncome = analysis.Player->GetTreasury().GetGoldYield() * FixedPoint{0.25f};
    expectedValue += ValueManager::DiscountFixedAmount(
        ValueManager::NormalizeYields(halfTreasury * FixedPoint{data->m_amount},
                                      GameCore::YIELD_GOLD, analysis.Player),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    expectedValue += ValueManager::DiscountTimedIncomeStream(
        ValueManager::NormalizeYields(halfIncome * FixedPoint{data->m_amount},
                                      GameCore::YIELD_GOLD, analysis.Player),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += expectedValue.AsInt();
    return true;
}

} // namespace GameCore::AI
