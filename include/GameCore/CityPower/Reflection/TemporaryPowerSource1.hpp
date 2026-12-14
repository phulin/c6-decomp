#pragma once

#include "xp2/types.hpp"
#include "c6/fixed_point.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::CityPower::Reflection {

class TemporaryPowerSource1 {
public:
    TemporaryPowerSource1();
    TemporaryPowerSource1& operator=(const TemporaryPowerSource1&);
    TemporaryPowerSource1(const TemporaryPowerSource1&);
    TemporaryPowerSource1(TemporaryPowerSource1&&);
    TemporaryPowerSource1& operator=(TemporaryPowerSource1&&);
    c6::FixedPointT<8> m_xAmount;  // 0x0
    GameCore::ResourceTypes m_eSource;  // 0x4
    alignas(8) GameCore::Player::CityID m_kFromCity;  // 0x8
};

} // namespace GameCore::CityPower::Reflection
