#include "GameCore/AI/AdjustInfluencePointsPerTurnEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9af0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustInfluencePointsPerTurnEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new InfluenceData();
    data->m_amount = amount;
    return data;
}

} // namespace GameCore::AI
