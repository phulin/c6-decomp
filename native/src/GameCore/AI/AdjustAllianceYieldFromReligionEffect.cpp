#include "GameCore/AI/AdjustAllianceYieldFromReligionEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20dc5e0
GameEffectAnalysis::AnalysisData* AdjustAllianceYieldFromReligionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const float amount = processor.GetNumericValue("Amount", 0).AsFloat();
    if (amount == 0.0f) return nullptr;
    auto data = std::make_unique<AllianceYieldData>();
    data->m_Amount = amount;
    return data.release();
}

} // namespace GameCore::AI
