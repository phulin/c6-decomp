#include "GameCore/AI/AdjustCityExtraAmenityForLuxuryDiversityEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c0a90
GameEffectAnalysis::AnalysisData* AdjustCityExtraAmenityForLuxuryDiversityEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new LuxuryDiversityData;
    data->m_amount = amount;
    return data;
}

} // namespace GameCore::AI
