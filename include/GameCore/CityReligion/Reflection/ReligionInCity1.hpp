#pragma once

#include "xp2/types.hpp"
#include "c6/fixed_point.hpp"

namespace GameCore::CityReligion::Reflection {

// Implicit special members.
// Linux XP2 RVA 0x271fb30 0x27203b0 0x27204c0 0x2720620 0x2720740
class ReligionInCity1 {
public:
    GameCore::ReligionTypes m_eReligion;  // 0x0
    int m_iFollowers;  // 0x4
    c6::FixedPointT<8> m_xPressure;  // 0x8
};

} // namespace GameCore::CityReligion::Reflection
