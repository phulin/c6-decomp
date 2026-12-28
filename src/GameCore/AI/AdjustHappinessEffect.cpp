#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustHappinessEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustHappinessEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_FOOD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9510
GameEffectAnalysis::AnalysisData * AdjustHappinessEffect::InitializeData(
    const GameEffects::ArgumentList & arguments) const {
    HappyData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {

        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5411, 0x33, 0) HappyData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c9600
bool AdjustHappinessEffect::Analyze(
    GameModifierAnalysis & analysis, const GameEffectAnalysis::AnalysisData * baseData,
    AiMapChanges &) const {
    const auto * data = static_cast<const HappyData *>(baseData);
    if (!data) return false;

    if (analysis.Player) {
        const auto stream = ValueManager::NormalizeYields(
            FixedPoint{data->m_amount >> 1}, GameCore::YIELD_FOOD, analysis.Player);
        const auto value =
            ValueManager::DiscountIncomeStream(
                stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(
                stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += value.AsInt();
    }
    return true;
}

} // namespace GameCore::AI
