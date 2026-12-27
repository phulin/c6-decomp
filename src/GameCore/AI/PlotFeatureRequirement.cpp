#include "Platform/Memory.hpp"
#include "GameCore/AI/PlotFeatureRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Feature/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "au/GameCore/AI/PlotFeatureRequirement.cpp.h"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0550
GameRequirementAnalysis::DataPtr PlotFeatureRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto featureIt = arguments.find("FeatureType");
    if (featureIt == arguments.end()) return nullptr;

    const auto& featureDefinitions = Definitions::GetFeatureDefinitions();
    const auto featureType = std::find_if(featureDefinitions.begin(), featureDefinitions.end(),
        // Linux XP2 RVA 0x20f2f70
        [featureIt](const Definition::Feature* const& feature) {
            return featureIt->second == feature->GetFeatureType();
        });
    if (featureType == featureDefinitions.end()) return nullptr;

    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1236, 0x33, 0) FeatureData;
    data->m_feature = FeatureTypes((*featureType)->GetCollectionIndex());
    return data;
}

// Linux XP2 RVA 0x20f06d0
GameRequirementAnalysis::DataPtr PlotFeatureRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1255, 0x33, 0) FeatureData;
    copy->m_feature = static_cast<const FeatureData*>(data)->m_feature;
    return copy;
}

// Linux XP2 RVA 0x20f0690
bool PlotFeatureRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.Plot != nullptr && data != nullptr) {
        const FeatureTypes& neededFeature = static_cast<const FeatureData*>(data)->m_feature;
        return analysis.Plot->GetFeature().GetType() == neededFeature;
    }
    return false;
}

} // namespace GameCore::AI
