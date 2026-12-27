#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/ReligionTypes.hpp"

namespace GameCore::City {

class ReligionInCity {
public:
    GameCore::ReligionTypes m_eReligion;
    int m_iFollowers;
    GameCore::FixedPoint m_xPressure;
    GameCore::FixedPoint m_xRemainder;
    bool m_bInitiationBonusPaid;
    // XP2 declaration 0x28c2b80
    ReligionInCity();
    // XP2 declaration 0x28c2bc0
    ReligionInCity(GameCore::ReligionTypes eReligion, int iFollowers, GameCore::FixedPoint xPressure, bool bInitiationBonusPaid);
};

} // namespace GameCore::City
