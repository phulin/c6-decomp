#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustDistrictFeaturesEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/Feature.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDistrictFeaturesEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d06c0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustDistrictFeaturesEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    DistrictFeatureData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    const auto feature = processor.GetDefinitionIndex("FeatureType", Definitions::GetFeatureDefinitions(), UINT32_MAX);
    if (district == UINT32_MAX || feature == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5586, 0x33, 0) DistrictFeatureData;
    data->m_district = DistrictTypes(int(district));
    data->m_feature = FeatureTypes(int(feature));
    return data;
}

// Linux XP2 RVA 0x20d07e0
bool AdjustDistrictFeaturesEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DistrictFeatureData*>(baseData);
    if (!data) return false;
    if (!analysis.City) return true;
    if (!analysis.Player) return true;
    const auto& cityAi = analysis.City->GetCityBuildAI();
    if (analysis.City->GetDistricts().GetDistrict(data->m_district, false)) return true;
    if (cityAi.GetBestLocationFor(data->m_district, false)) return true;
    if (!cityAi.HasFeature(data->m_feature, false, true)) return true;
    const int bonus = ValueManager::DiscountFixedAmount(
        FixedPoint{25}, FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    analysis.ExpectedBonusValue += bonus;
    return true;
}

} // namespace GameCore::AI
