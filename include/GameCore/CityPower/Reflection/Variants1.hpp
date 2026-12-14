#pragma once

#include "XP2/Types.hpp"
#include "FixedPointT.hpp"

namespace GameCore::CityPower::Reflection {

class Variants1 {
public:
    Variants1();
    Variants1& operator=(const Variants1&);
    c6::FixedPointT<8> m_xFreePower;  // 0x0
    c6::FixedPointT<8> m_xTemporaryPower;  // 0x4
    c6::FixedPointT<8> m_xRequiredPower;  // 0x8
    bool m_bFullyPowered;  // 0xc
    bool m_bFullyPoweredByActiveProject;  // 0xd
};

} // namespace GameCore::CityPower::Reflection
