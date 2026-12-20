#include "GameCore/AI/PlotAdjacentToDistrictRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ed9d0
GameRequirementAnalysis::DataPtr PlotAdjacentToDistrictRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<AdjacentDistrictData>();
    copy->m_district = static_cast<const AdjacentDistrictData*>(data)->m_district;
    return copy.release();
}

} // namespace GameCore::AI
