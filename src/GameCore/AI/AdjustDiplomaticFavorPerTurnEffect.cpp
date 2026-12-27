#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustDiplomaticFavorPerTurnEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDiplomaticFavorPerTurnEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_FAVOR;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c7670
GameEffectAnalysis::AnalysisData* AdjustDiplomaticFavorPerTurnEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3272, 0x33, 0) FavorPerTurnData;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    data->m_amount = processor.GetNumericValue("Amount", 0).AsInt();
    return data;
}

// Linux XP2 RVA 0x20c7760
bool AdjustDiplomaticFavorPerTurnEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;

    const auto& data = *static_cast<const FavorPerTurnData*>(baseData);
    const auto income = ValueManager::NormalizePseudoYields(
        FixedPoint{data.m_amount}, GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR,
        analysis.Player, static_cast<PlayerTypes>(-1));
    const auto value = ValueManager::DiscountIncomeStream(
                           income, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
                       ValueManager::DiscountIncomeStream(
                           income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI
