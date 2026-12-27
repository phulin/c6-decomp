#pragma once
#include "GameCore/City/RequiredPowerSource.hpp"
namespace GameCore::City {
inline RequiredPowerSource::RequiredPowerSource(GameCore::FixedPoint xAmount, GameCore::BuildingTypes eBuildingSource, GameCore::ProjectTypes eProjectSource)
    : m_xAmount(xAmount), m_eBuildingSource(eBuildingSource), m_eProjectSource(eProjectSource) {}
}
namespace GameCore::City {
inline RequiredPowerSource::RequiredPowerSource()
    : RequiredPowerSource(FixedPoint(0), BuildingTypes::NO_BUILDING, ProjectTypes::NO_PROJECT) {}
}
