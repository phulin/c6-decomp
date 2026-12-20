#include "GameCore/AI/AdjustAllianceScienceEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20dc1c0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustAllianceScienceEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new AllianceScienceData();
    data->m_Amount = amount;
    return data;
}

} // namespace GameCore::AI
