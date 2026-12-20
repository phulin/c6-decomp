#include "GameCore/AI/AdjustPolicyAmenityEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ca6a0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPolicyAmenityEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new PolicyAmenityData();
    data->m_amount = amount;
    return data;
}

} // namespace GameCore::AI
