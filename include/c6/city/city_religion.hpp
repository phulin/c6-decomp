#pragma once

#if 0 // XP2 scaffold
// GameCore::City::CityReligiousPressure
namespace GameCore::City {
struct CityReligiousPressure {
public:
    // XP2 declaration 0x28c53a0
    CityReligiousPressure();
    // XP2 declaration 0x28c5ab0
    CityReligiousPressure(const GameCore::City::CityReligiousPressure &);
    // XP2 declaration 0x28c5c10
    CityReligiousPressure(GameCore::City::CityReligiousPressure &&);
    // XP2 declaration 0x28c5c60
    GameCore::City::CityReligiousPressure & operator=(const GameCore::City::CityReligiousPressure &);
    // XP2 declaration 0x28c5df0
    GameCore::City::CityReligiousPressure & operator=(GameCore::City::CityReligiousPressure &&);
    GameCore::Player::CityID kCityID;  // offset 0x0
    GameCore::ReligionTypes eReligionType;  // offset 0x8
    GameCore::FixedPoint xReligiousPressureFromCity;  // offset 0xc
    GameCore::FixedPoint xReligiousPressureFromTrade;  // offset 0x10
    // XP2 declaration 0x271fbf0
    GameCore::FixedPoint GetReligiousPressureTotal() const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::ReligionInCity
namespace GameCore::City {
class ReligionInCity {
public:
    // XP2 declaration 0x28af4d0
    ReligionInCity(const GameCore::City::ReligionInCity &);
    // XP2 declaration 0x28af5c0
    ReligionInCity(GameCore::City::ReligionInCity &&);
    // XP2 declaration 0x28c2b80
    ReligionInCity();
    // XP2 declaration 0x28c2bc0
    ReligionInCity(GameCore::ReligionTypes eReligion, int iFollowers, GameCore::FixedPoint xPressure, bool bInitiationBonusPaid);
    GameCore::ReligionTypes m_eReligion;  // offset 0x0
    int m_iFollowers;  // offset 0x4
    GameCore::FixedPoint m_xPressure;  // offset 0x8
    GameCore::FixedPoint m_xRemainder;  // offset 0xc
    bool m_bInitiationBonusPaid;  // offset 0x10
};
}
#endif // XP2 scaffold
