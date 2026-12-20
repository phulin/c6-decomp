#include "GameCore/AI/AdjustEraScoreCivicBoostEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d3d30
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustEraScoreCivicBoostEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new EraScoreData();
    data->m_amount = amount;
    return data;
}

} // namespace GameCore::AI
