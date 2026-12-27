#pragma once
#include "GameCore/Player/DistrictUnlockTech.hpp"
namespace GameCore::Player {
inline DistrictUnlockTech::DistrictUnlockTech()
    : m_eDistrict(static_cast<decltype(m_eDistrict)>(-1)), m_eTechnology(static_cast<decltype(m_eTechnology)>(-1)) {}
}
