#include "GameCore/AI/AdjustUnitSightEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d0250
GameEffectAnalysis::AnalysisData* AdjustUnitSightEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new SightData;
    data->m_amount = amount;
    return data;
}

} // namespace GameCore::AI
