#include "GameCore/AI/GrantFaithFromFeature.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d5830
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantFaithFromFeature::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new FaithData();
    data->m_amount = amount;
    return data;
}

} // namespace GameCore::AI
