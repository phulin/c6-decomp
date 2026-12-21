#include "FixedPointT.inl"
#include "GameCore/City/ReligionInCity.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x28c2b80
ReligionInCity::ReligionInCity() {
    m_eReligion = ReligionTypes(-1);
    m_iFollowers = 0;
    m_xPressure = 0;
    m_bInitiationBonusPaid = false;
}

// Linux XP2 RVA 0x28c2bc0
ReligionInCity::ReligionInCity(GameCore::ReligionTypes eReligion, int iFollowers, GameCore::FixedPoint xPressure, bool bInitiationBonusPaid)
    : m_eReligion(eReligion), m_iFollowers(iFollowers), m_xPressure(xPressure),
      m_bInitiationBonusPaid(bInitiationBonusPaid) {}

} // namespace GameCore::City
