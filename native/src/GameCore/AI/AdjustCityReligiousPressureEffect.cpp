#include "GameCore/AI/AdjustCityReligiousPressureEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c2280
GameEffectAnalysis::AnalysisData* AdjustCityReligiousPressureEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<CityReligionData>();
    data->m_amount = float(amount) * 0.01f;
    return data.release();
}

} // namespace GameCore::AI
