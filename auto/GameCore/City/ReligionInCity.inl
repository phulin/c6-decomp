#pragma once
#include "GameCore/City/ReligionInCity.hpp"
namespace GameCore::City {
inline ReligionInCity::ReligionInCity() {
    m_eReligion = ReligionTypes(-1);
    m_iFollowers = 0;
    m_xPressure = 0;
    m_bInitiationBonusPaid = false;
}
}
