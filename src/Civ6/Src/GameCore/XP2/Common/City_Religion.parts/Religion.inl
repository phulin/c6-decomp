#pragma once

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

namespace GameCore::City {

// Linux XP2 RVA 0x2002a80
inline ReligionTypes Religion::GetMajorityReligion() const {
    return m_eMajorityReligion;
}

} // namespace GameCore::City
