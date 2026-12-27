#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustDiplomaticFavorEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDiplomaticFavorEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_FAVOR;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c74b0
GameEffectAnalysis::AnalysisData* AdjustDiplomaticFavorEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3245, 0x33, 0) PlayerFavorData;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    data->m_amount = processor.GetNumericValue("Amount", 0).AsInt();
    return data;
}

// Linux XP2 RVA 0x20c75a0
bool AdjustDiplomaticFavorEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const PlayerFavorData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;

    const FixedPoint value = ValueManager::NormalizePseudoYields(
        FixedPoint{data->m_amount}, GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR,
        analysis.Player, static_cast<PlayerTypes>(-1));
    const auto discounted = ValueManager::DiscountTimedIncomeStream(
        value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += discounted.AsInt();
    return true;
}

} // namespace GameCore::AI
