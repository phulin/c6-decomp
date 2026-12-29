#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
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

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustWonderFeaturesEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d08d0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustWonderFeaturesEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    WonderFeatureData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto feature = processor.GetDefinitionIndex("FeatureType", Definitions::GetFeatureDefinitions(), UINT32_MAX);
    if (feature != UINT32_MAX) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5630, 0x33, 0) WonderFeatureData;
        data->m_feature = FeatureTypes(int(feature));
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20d09a0
bool AdjustWonderFeaturesEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const WonderFeatureData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player) return true;
    const auto& build = analysis.City->GetCityBuildAI();
    if (build.HasFeature(data->m_feature, false, true)) {
        const auto value = ValueManager::DiscountFixedAmount(
            FixedPoint{25}, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += unsigned(value.AsInt());
    }
    return true;
}

} // namespace GameCore::AI
