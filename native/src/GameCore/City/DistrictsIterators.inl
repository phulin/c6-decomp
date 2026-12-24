#pragma once

#include "GameCore/City/Districts.hpp"
#include "Types/Vector.inl"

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
