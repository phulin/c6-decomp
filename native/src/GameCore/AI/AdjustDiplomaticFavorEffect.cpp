#include "GameCore/AI/AdjustDiplomaticFavorEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c74b0
GameEffectAnalysis::AnalysisData* AdjustDiplomaticFavorEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    auto data = std::make_unique<PlayerFavorData>();
    const GameEffects::ArgumentProcessor processor(arguments, {});
    data->m_amount = processor.GetNumericValue("Amount", 0).AsInt();
    return data.release();
}

} // namespace GameCore::AI
