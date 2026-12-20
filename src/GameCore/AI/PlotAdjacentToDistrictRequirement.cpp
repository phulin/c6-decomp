#include "GameCore/AI/PlotAdjacentToDistrictRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Simulation/PlotRequirements.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20ed790
GameRequirementAnalysis::DataPtr PlotAdjacentToDistrictRequirement::InitializeData(const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto found = arguments.find("DistrictType");
    if (found == arguments.end()) return nullptr;
    auto data = std::make_unique<AdjacentDistrictData>();
    // Linux XP2 RVA 0x20f2470
    const auto matches = [&found](const Definition::District* const& row) {
        return found->second == row->GetDistrictType();
    };
    for (const auto& row : Definitions::GetDistrictDefinitions()) {
        if (!matches(row.get())) continue;
        data->m_district = DistrictTypes(row->GetCollectionIndex());
        return data.release();
    }
    // XP2 leaves the field unwritten on an unknown type. Fail closed.
    data->m_district = DistrictTypes{-1};
    return data.release();
}

// Linux XP2 RVA 0x20ed8e0
bool PlotAdjacentToDistrictRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges& changes) const {
    const auto* data = static_cast<const AdjacentDistrictData*>(baseData);
    if (!data || data->m_district == DistrictTypes{-1}) return false;
    bool matched = false;
    Simulation::PlotRequirements::VisitAdjacent(analysis.Plot,
        // Linux XP2 RVA 0x20f25b0
        [&matched, &changes, data](const Map::Plot::Instance* plot) {
            const auto proposal = std::find_if(changes.begin(), changes.end(),
                // Linux XP2 RVA 0x20f2650
                [plot](const AiMapChange& change) { return change.PlotIndex == plot->plot.index; });
            matched |= proposal != changes.end() && proposal->AddedDistrict == data->m_district;
            matched |= plot->GetDistrictType() == int(data->m_district);
        });
    return matched;
}

// Linux XP2 RVA 0x20ed9d0
GameRequirementAnalysis::DataPtr PlotAdjacentToDistrictRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<AdjacentDistrictData>();
    copy->m_district = static_cast<const AdjacentDistrictData*>(data)->m_district;
    return copy.release();
}

// Linux XP2 RVA 0x20f3170
PlotAdjacentToDistrictRequirement::AdjacentDistrictData::AdjacentDistrictData() = default;

// Linux XP2 RVA 0x20f38c0
PlotAdjacentToDistrictRequirement::AdjacentDistrictData::~AdjacentDistrictData() = default;

} // namespace GameCore::AI
