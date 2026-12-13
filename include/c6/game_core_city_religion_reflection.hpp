#pragma once

#if 0 // XP2 scaffold
// GameCore::CityReligion::Reflection::CityReligiousPressure
namespace GameCore::CityReligion::Reflection {
struct CityReligiousPressure {
public:
    // XP2 declaration 0x271fbc0
    CityReligiousPressure();
    // XP2 declaration 0x2720070
    GameCore::CityReligion::Reflection::CityReligiousPressure & operator=(const GameCore::CityReligion::Reflection::CityReligiousPressure &);
    // XP2 declaration 0x27201b0
    CityReligiousPressure(const GameCore::CityReligion::Reflection::CityReligiousPressure &);
    // XP2 declaration 0x2720980
    CityReligiousPressure(GameCore::CityReligion::Reflection::CityReligiousPressure &&);
    // XP2 declaration 0x2720ad0
    GameCore::CityReligion::Reflection::CityReligiousPressure & operator=(GameCore::CityReligion::Reflection::CityReligiousPressure &&);
    GameCore::Player::CityID kCityID;  // offset 0x0
    GameCore::ReligionTypes eReligionType;  // offset 0x8
    GameCore::FixedPoint xReligiousPressureTotal;  // offset 0xc
    GameCore::FixedPoint xReligiousPressureFromCity;  // offset 0x10
    GameCore::FixedPoint xReligiousPressureFromTrade;  // offset 0x14
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::CityReligion::Reflection::ReligionInCity1
namespace GameCore::CityReligion::Reflection {
struct ReligionInCity1 {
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
    GameCore::ReligionTypes m_eReligion;  // offset 0x0
    int m_iFollowers;  // offset 0x4
    GameCore::FixedPoint m_xPressure;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::CityReligion::Reflection::Variants1
namespace GameCore::CityReligion::Reflection {
struct Variants1 {
public:
    // XP2 declaration 0x2718120
    Variants1();
    // XP2 declaration 0x271fd90
    GameCore::CityReligion::Reflection::Variants1 & operator=(const GameCore::CityReligion::Reflection::Variants1 &);
    GameCore::ReligionTypes m_eMajorityReligion;  // offset 0x0
    GameCore::BeliefTypes m_eActivePantheon;  // offset 0x4
    GameCore::FixedPoint m_xPressureFromCity;  // offset 0x8
    GameCore::ReligionTypes m_eNextReligion;  // offset 0xc
    int m_iTurnsToNextReligion;  // offset 0x10
};
}
#endif // XP2 scaffold
