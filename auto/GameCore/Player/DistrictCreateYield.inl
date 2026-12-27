#pragma once
#include "GameCore/Player/DistrictCreateYield.hpp"
namespace GameCore::Player {
inline DistrictCreateYield::DistrictCreateYield()
    : m_eDistrict(static_cast<decltype(m_eDistrict)>(-1)), m_eYield(static_cast<decltype(m_eYield)>(-1)), m_iAmount(0), m_bYieldBasedOnAppeal(false),
      m_bMustReplaceImprovement(false), m_eImprovement(static_cast<decltype(m_eImprovement)>(-1)) {}
}
