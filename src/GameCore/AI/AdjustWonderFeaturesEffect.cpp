#include "GameCore/AI/AdjustWonderFeaturesEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/District.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d08d0
GameEffectAnalysis::AnalysisData* AdjustWonderFeaturesEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto feature = processor.GetDefinitionIndex("FeatureType", Definitions::GetFeatureDefinitions(), UINT32_MAX);
    if (feature == UINT32_MAX) return nullptr;
    auto data = std::make_unique<WonderFeatureData>();
    data->m_feature = FeatureTypes(int(feature));
    return data.release();
}

// Linux XP2 RVA 0x20d09a0
bool AdjustWonderFeaturesEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const WonderFeatureData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player || !analysis.City->m_pCityBuildAI) return true;
    const auto& build = analysis.City->GetCityBuildAI();
    if (build.HasFeature(data->m_feature, false, true)) {
        const auto value = ValueManager::DiscountFixedAmount(
            FixedPoint{25}, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20df660
AdjustWonderFeaturesEffect::WonderFeatureData::WonderFeatureData() = default;

// Linux XP2 RVA 0x20e1c50
AdjustWonderFeaturesEffect::WonderFeatureData::~WonderFeatureData() = default;

} // namespace GameCore::AI
