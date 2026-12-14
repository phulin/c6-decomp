#pragma once

#include "xp2/types.hpp"
#include "c6/fixed_point.hpp"

namespace GameCore::CityReligion::Reflection {

// Implicit special members.
// Linux XP2 RVA 0x2718120 0x271fd90
class Variants1 {
public:
    GameCore::ReligionTypes m_eMajorityReligion;  // 0x0
    GameCore::BeliefTypes m_eActivePantheon;  // 0x4
    c6::FixedPointT<8> m_xPressureFromCity;  // 0x8
    GameCore::ReligionTypes m_eNextReligion;  // 0xc
    int m_iTurnsToNextReligion;  // 0x10
};

} // namespace GameCore::CityReligion::Reflection
