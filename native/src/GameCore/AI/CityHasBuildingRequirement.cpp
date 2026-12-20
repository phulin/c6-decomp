#include "GameCore/AI/CityHasBuildingRequirement.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ee7d0
GameRequirementAnalysis::DataPtr CityHasBuildingRequirement::clone(DataPtr data) const {
    auto* copy = new BuildingTypeData;
    copy->m_buildingType = static_cast<const BuildingTypeData*>(data)->m_buildingType;
    return copy;
}

} // namespace GameCore::AI
