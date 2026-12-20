#include "GameCore/AI/AdjustDiplomaticPointsEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c7870
GameEffectAnalysis::AnalysisData* AdjustDiplomaticPointsEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    auto data = std::make_unique<DiploPointsData>();
    const GameEffects::ArgumentProcessor processor(arguments, {});
    data->m_amount = processor.GetNumericValue("Amount", 0).AsInt();
    return data.release();
}

} // namespace GameCore::AI
