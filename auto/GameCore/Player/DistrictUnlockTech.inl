#pragma once
#include "GameCore/Player/DistrictUnlockTech.hpp"
namespace GameCore::Player {
inline DistrictUnlockTech::DistrictUnlockTech()
    : m_eDistrict(static_cast<decltype(m_eDistrict)>(-1)), m_eTechnology(static_cast<decltype(m_eTechnology)>(-1)) {}
}
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString DistrictUnlockTech::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDistrict=%i, m_eTechnology=%i", m_eDistrict, m_eTechnology);
    return text;
}
}
