#include "GameCore/City/Religion.hpp"
#include "GameCore/ParentPtr.inl"

namespace GameCore::City {

// Linux XP2 RVA 0x28c52a0
const Instance& Religion::GetCity() const {
    return *m_pCity;
}

// Linux XP2 RVA 0x2002a80
ReligionTypes Religion::GetMajorityReligion() const {
    return m_eMajorityReligion;
}

// Linux XP2 RVA 0x271fac0
ReligionTypes Religion::GetNextReligion() const {
    return m_eNextReligion;
}

// Linux XP2 RVA 0x2939160
ReligionTypes Religion::GetLastRealReligion() const {
    return m_ePreviousRealReligion;
}

} // namespace GameCore::City
