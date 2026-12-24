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

} // namespace GameCore::City
