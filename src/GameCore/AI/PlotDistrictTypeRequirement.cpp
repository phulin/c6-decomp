#include "GameCore/AI/PlotDistrictTypeRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0350
GameRequirementAnalysis::DataPtr PlotDistrictTypeRequirement::InitializeData(const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto found = arguments.find("DistrictType");
    if (found == arguments.end()) return nullptr;
    auto data = std::make_unique<DistrictTypeData>();
    // Linux XP2 RVA 0x20f2f00
    const auto matches = [&found](const Definition::District* const& row) {
        return found->second == row->GetDistrictType();
    };
    for (const auto& row : Definitions::GetDistrictDefinitions()) {
        if (!matches(row.get())) continue;
        data->m_district = DistrictTypes(row->GetCollectionIndex());
        return data.release();
    }
    // XP2 leaves this field unwritten on a miss. Keep invalid rules from matching.
    data->m_district = DistrictTypes{-1};
    return data.release();
}

// Linux XP2 RVA 0x20f04a0
bool PlotDistrictTypeRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DistrictTypeData*>(baseData);
    if (!analysis.Plot) return false;
    const int district = analysis.Plot->GetDistrictType();
    return data && district != -1 && analysis.Plot->GetDistrictType() == int(data->m_district);
}

// Linux XP2 RVA 0x20f0500
GameRequirementAnalysis::DataPtr PlotDistrictTypeRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<DistrictTypeData>();
    copy->m_district = static_cast<const DistrictTypeData*>(data)->m_district;
    return copy.release();
}

// Linux XP2 RVA 0x20f34b0
PlotDistrictTypeRequirement::DistrictTypeData::DistrictTypeData() = default;

// Linux XP2 RVA 0x20f3b80
PlotDistrictTypeRequirement::DistrictTypeData::~DistrictTypeData() = default;

} // namespace GameCore::AI
