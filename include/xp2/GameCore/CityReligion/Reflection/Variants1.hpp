#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::CityReligion::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x2718120
    Variants1();
    // XP2 declaration 0x271fd90
    GameCore::CityReligion::Reflection::Variants1 & operator=(const GameCore::CityReligion::Reflection::Variants1 &);
private:
    GameCore::ReligionTypes m_eMajorityReligion;  // 0x0
    GameCore::BeliefTypes m_eActivePantheon;  // 0x4
    GameCore::FixedPoint m_xPressureFromCity;  // 0x8
    GameCore::ReligionTypes m_eNextReligion;  // 0xc
    int m_iTurnsToNextReligion;  // 0x10
};

} // namespace xp2::GameCore::CityReligion::Reflection
