#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustWonderFeaturesEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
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
