#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::CityReligion::Reflection {

class ReligionInCity1 {
public:
    // XP2 declaration 0x271fb30
    ReligionInCity1();
    // XP2 declaration 0x27203b0
    GameCore::CityReligion::Reflection::ReligionInCity1 & operator=(const GameCore::CityReligion::Reflection::ReligionInCity1 &);
    // XP2 declaration 0x27204c0
    ReligionInCity1(const GameCore::CityReligion::Reflection::ReligionInCity1 &);
    // XP2 declaration 0x2720620
    ReligionInCity1(GameCore::CityReligion::Reflection::ReligionInCity1 &&);
    // XP2 declaration 0x2720740
    GameCore::CityReligion::Reflection::ReligionInCity1 & operator=(GameCore::CityReligion::Reflection::ReligionInCity1 &&);
private:
    GameCore::ReligionTypes m_eReligion;  // 0x0
    int m_iFollowers;  // 0x4
    GameCore::FixedPoint m_xPressure;  // 0x8
};

} // namespace xp2::GameCore::CityReligion::Reflection
