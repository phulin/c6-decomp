#include "GameCore/AI/PlotDistrictTypeRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Map/Plot/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0500
GameRequirementAnalysis::DataPtr PlotDistrictTypeRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<DistrictTypeData>();
    copy->m_district = static_cast<const DistrictTypeData*>(data)->m_district;
    return copy.release();
}

// Linux XP2 RVA 0x20f04a0
bool PlotDistrictTypeRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DistrictTypeData*>(baseData);
    if (!analysis.Plot) return false;
    const auto district = analysis.Plot->GetDistrictType();
    return data && district != static_cast<DistrictTypes>(-1) && analysis.Plot->GetDistrictType() == data->m_district;
}

} // namespace GameCore::AI
