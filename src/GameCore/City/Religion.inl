#pragma once

#include "GameCore/City/Religion.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x2002a80
inline ReligionTypes Religion::GetMajorityReligion() const {
    return m_eMajorityReligion;
}

} // namespace GameCore::City
