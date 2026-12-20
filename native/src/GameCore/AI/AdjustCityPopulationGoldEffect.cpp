#include "GameCore/AI/AdjustCityPopulationGoldEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c4650
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityPopulationGoldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new PopulationGoldData();
    data->m_amount = amount;
    return data;
}

} // namespace GameCore::AI
