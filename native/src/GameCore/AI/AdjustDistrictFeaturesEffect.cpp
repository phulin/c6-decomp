#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustDistrictFeaturesEffect.hpp"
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

} // namespace GameCore::AI
