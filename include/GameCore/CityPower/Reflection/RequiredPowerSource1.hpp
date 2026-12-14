#pragma once

#include "XP2/Types.hpp"
#include "FixedPointT.hpp"

namespace GameCore::CityPower::Reflection {

class RequiredPowerSource1 {
public:
    RequiredPowerSource1();
    RequiredPowerSource1& operator=(const RequiredPowerSource1&);
    RequiredPowerSource1(const RequiredPowerSource1&);
    RequiredPowerSource1(RequiredPowerSource1&&);
    RequiredPowerSource1& operator=(RequiredPowerSource1&&);
    c6::FixedPointT<8> m_xAmount;  // 0x0
    GameCore::BuildingTypes m_eBuildingSource;  // 0x4
    GameCore::ProjectTypes m_eProjectSource;  // 0x8
};

} // namespace GameCore::CityPower::Reflection
