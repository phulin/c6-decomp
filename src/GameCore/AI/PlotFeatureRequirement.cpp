#include "GameCore/Definition/Feature.hpp"
#include "GameCore/AI/PlotFeatureRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0550
GameRequirementAnalysis::DataPtr PlotFeatureRequirement::InitializeData(const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto found = arguments.find("FeatureType");
    if (found == arguments.end()) return nullptr;
    // Linux XP2 RVA 0x20f2f70
    const auto matches = [&found](const Definition::Feature* const& row) {
        return found->second == row->GetFeatureType();
    };
    for (const auto& row : Definitions::GetFeatureDefinitions()) {
        if (!matches(row.get())) continue;
        auto data = std::make_unique<FeatureData>();
        data->m_feature = FeatureTypes(row->GetCollectionIndex());
        return data.release();
    }
    return nullptr;
}

// Linux XP2 RVA 0x20f0690
bool PlotFeatureRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    const auto* data = static_cast<const FeatureData*>(baseData);
    return data && analysis.Plot && analysis.Plot->GetFeature().GetType() == int(data->m_feature);
}

// Linux XP2 RVA 0x20f06d0
GameRequirementAnalysis::DataPtr PlotFeatureRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<FeatureData>();
    copy->m_feature = static_cast<const FeatureData*>(data)->m_feature;
    return copy.release();
}

// Linux XP2 RVA 0x20f34d0
PlotFeatureRequirement::FeatureData::FeatureData() = default;

// Linux XP2 RVA 0x20f3ba0
PlotFeatureRequirement::FeatureData::~FeatureData() = default;

} // namespace GameCore::AI
