#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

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
private:
    GameCore::ReligionTypes m_eReligion;  // 0x0
    int m_iFollowers;  // 0x4
    GameCore::FixedPoint m_xPressure;  // 0x8
    GameCore::FixedPoint m_xRemainder;  // 0xc
    bool m_bInitiationBonusPaid;  // 0x10
};

} // namespace xp2::GameCore::City
