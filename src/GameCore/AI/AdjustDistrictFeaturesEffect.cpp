#include "GameCore/AI/AdjustDistrictFeaturesEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/District.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d06c0
GameEffectAnalysis::AnalysisData* AdjustDistrictFeaturesEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    const auto feature = processor.GetDefinitionIndex("FeatureType", Definitions::GetFeatureDefinitions(), UINT32_MAX);
    if (district == UINT32_MAX || feature == UINT32_MAX) return nullptr;
    auto data = std::make_unique<DistrictFeatureData>();
    data->m_district = DistrictTypes(int(district));
    data->m_feature = FeatureTypes(int(feature));
    return data.release();
}

// Linux XP2 RVA 0x20d07e0
bool AdjustDistrictFeaturesEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DistrictFeatureData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player || !analysis.City->m_pCityBuildAI) return true;
    const auto& build = analysis.City->GetCityBuildAI();
    const auto* districts = analysis.City->GetDistricts().production;
    if (!districts || districts->GetDistrict(int(data->m_district), false) ||
        build.GetBestLocationFor(data->m_district, false)) return true;
    if (build.HasFeature(data->m_feature, false, true)) {
        const auto value = ValueManager::DiscountFixedAmount(
            FixedPoint{25}, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20df640
AdjustDistrictFeaturesEffect::DistrictFeatureData::DistrictFeatureData() = default;

// Linux XP2 RVA 0x20e1c30
AdjustDistrictFeaturesEffect::DistrictFeatureData::~DistrictFeatureData() = default;

} // namespace GameCore::AI
