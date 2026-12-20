#include "GameCore/AI/AdjustUnitGrantExperienceEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cdd60
GameEffectAnalysis::AnalysisData* AdjustUnitGrantExperienceEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto data = std::make_unique<XpData>();
    data->m_amount = processor.GetNumericValue("Amount", 0).AsInt();
    return data.release();
}

} // namespace GameCore::AI
