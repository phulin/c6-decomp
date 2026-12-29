#pragma once

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

namespace GameCore::City {

// Linux XP2 RVA 0x285fa70
inline Districts::DistrictIDList::const_iterator Districts::Begin() const {
    return m_kDistricts.begin();
}

// Linux XP2 RVA 0x285fa80
inline Districts::DistrictIDList::const_iterator Districts::End() const {
    return m_kDistricts.end();
}

// Linux XP2 RVA 0x200dd00
inline Districts::DistrictIDList::const_iterator Districts::begin() const {
    return m_kDistricts.begin();
}

// Linux XP2 RVA 0x200dd10
inline Districts::DistrictIDList::const_iterator Districts::end() const {
    return m_kDistricts.end();
}

} // namespace GameCore::City
