#include "GameCore/Definition/Feature.hpp"
#include "GameCore/AI/PlotAdjacentToFeatureRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Simulation/PlotRequirements.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20edba0
GameRequirementAnalysis::DataPtr PlotAdjacentToFeatureRequirement::InitializeData(const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto found = arguments.find("FeatureType");
    if (found == arguments.end()) return nullptr;
    // Linux XP2 RVA 0x20f2850
    const auto matches = [&found](const Definition::Feature* const& row) {
        return found->second == row->GetFeatureType();
    };
    for (const auto& row : Definitions::GetFeatureDefinitions()) {
        if (!matches(row.get())) continue;
        auto data = std::make_unique<AdjacentFeatureData>();
        data->m_feature = FeatureTypes(row->GetCollectionIndex());
        return data.release();
    }
    return nullptr;
}

// Linux XP2 RVA 0x20edce0
bool PlotAdjacentToFeatureRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AdjacentFeatureData*>(baseData);
    if (!data) return false;
    bool matched = false;
    Simulation::PlotRequirements::VisitAdjacent(analysis.Plot,
        // Linux XP2 RVA 0x20f2990
        [&matched, data](const Map::Plot::Instance* plot) {
            matched |= plot->GetFeature().GetType() == int(data->m_feature);
        });
    return matched;
}

// Linux XP2 RVA 0x20eddb0
GameRequirementAnalysis::DataPtr PlotAdjacentToFeatureRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<AdjacentFeatureData>();
    copy->m_feature = static_cast<const AdjacentFeatureData*>(data)->m_feature;
    return copy.release();
}

// Linux XP2 RVA 0x20f3190
PlotAdjacentToFeatureRequirement::AdjacentFeatureData::AdjacentFeatureData() = default;

// Linux XP2 RVA 0x20f3900
PlotAdjacentToFeatureRequirement::AdjacentFeatureData::~AdjacentFeatureData() = default;

} // namespace GameCore::AI
