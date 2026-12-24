#include "FixedPointT.inl"
#include "GameCore/City/RequiredPowerSource.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x28c0430
RequiredPowerSource::RequiredPowerSource(GameCore::FixedPoint xAmount, GameCore::BuildingTypes eBuildingSource, GameCore::ProjectTypes eProjectSource)
    : m_xAmount(xAmount), m_eBuildingSource(eBuildingSource), m_eProjectSource(eProjectSource) {}

// Linux XP2 RVA 0x28c15f0
RequiredPowerSource::RequiredPowerSource()
    : RequiredPowerSource(FixedPoint(0), BuildingTypes::NO_BUILDING, ProjectTypes::NO_PROJECT) {}

} // namespace GameCore::City
