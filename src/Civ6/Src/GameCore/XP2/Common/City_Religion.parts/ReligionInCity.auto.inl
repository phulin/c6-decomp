#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
namespace GameCore::City {
inline ReligionInCity::ReligionInCity() {
    m_eReligion = ReligionTypes(-1);
    m_iFollowers = 0;
    m_xPressure = 0;
    m_bInitiationBonusPaid = false;
}
}
namespace GameCore::City {
inline ReligionInCity::ReligionInCity(GameCore::ReligionTypes eReligion, int iFollowers, GameCore::FixedPoint xPressure, bool bInitiationBonusPaid)
    : m_eReligion(eReligion), m_iFollowers(iFollowers), m_xPressure(xPressure),
      m_bInitiationBonusPaid(bInitiationBonusPaid) {}
}
