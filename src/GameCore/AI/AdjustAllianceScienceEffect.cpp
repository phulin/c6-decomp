#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustAllianceScienceEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustAllianceScienceEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_SCIENCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20dc1c0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustAllianceScienceEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    AllianceScienceData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8850, 0x33, 0) AllianceScienceData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20dc2b0
bool AdjustAllianceScienceEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AllianceScienceData*>(baseData);
    if (!data) return false;
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1)) return true;
    const auto income = ValueManager::NormalizeYields(
        FixedPoint{data->m_Amount}, YIELD_SCIENCE, analysis.Player) * FixedPoint{0.5f};
    const auto value = ValueManager::DiscountTimedIncomeStream(income,
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI
