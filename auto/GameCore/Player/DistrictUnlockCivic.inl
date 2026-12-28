#pragma once
#include "GameCore/Player/DistrictUnlockCivic.hpp"
namespace GameCore::Player {
inline DistrictUnlockCivic::DistrictUnlockCivic()
    : m_eDistrict(static_cast<decltype(m_eDistrict)>(-1)), m_eCivic(static_cast<decltype(m_eCivic)>(-1)) {}
}
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString DistrictUnlockCivic::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDistrict=%i, m_eCivic=%i", m_eDistrict, m_eCivic);
    return text;
}
}
