#pragma once
#include "GameCore/Player/DistrictUnlockCivic.hpp"
namespace GameCore::Player {
inline DistrictUnlockCivic::DistrictUnlockCivic()
    : m_eDistrict(static_cast<decltype(m_eDistrict)>(-1)), m_eCivic(static_cast<decltype(m_eCivic)>(-1)) {}
}
