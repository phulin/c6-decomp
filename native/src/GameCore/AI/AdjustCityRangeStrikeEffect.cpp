#include "GameCore/AI/AdjustCityRangeStrikeEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c20f0
GameEffectAnalysis::AnalysisData* AdjustCityRangeStrikeEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<CityRangeStrikeData>();
    data->m_multiplier = amount;
    return data.release();
}

} // namespace GameCore::AI
