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
#include "AutoVariableString.hpp"
namespace GameCore::City {
inline AutoVariableString RequiredPowerSource::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("m_xAmount=%d, m_eBuildingSource=%d, m_eProjectSource=%d",
        m_xAmount.AsFloat(), m_eBuildingSource, m_eProjectSource);
    return text;
}
}
