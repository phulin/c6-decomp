#include "GameCore/AI/AdjustGovernorPointsEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c8130
GameEffectAnalysis::AnalysisData* AdjustGovernorPointsEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int delta = processor.GetNumericValue("Delta", 0).AsInt();
    if (!delta) return nullptr;
    auto data = std::make_unique<GovernorData>();
    data->m_amount = delta;
    return data.release();
}

} // namespace GameCore::AI
