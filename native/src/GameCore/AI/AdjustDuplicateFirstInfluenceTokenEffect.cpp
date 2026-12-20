#include "GameCore/AI/AdjustDuplicateFirstInfluenceTokenEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d8810
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustDuplicateFirstInfluenceTokenEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new TokenData();
    data->m_Amount = amount;
    return data;
}

} // namespace GameCore::AI
