#pragma once
#include "GameCore/Player/ReligionBuildingYieldModifier.hpp"
namespace GameCore::Player {
inline ReligionBuildingYieldModifier::ReligionBuildingYieldModifier()
    : m_eYield(YieldTypes(-1)),
      m_iMultiplier(0),
      m_bFounderOnly(true) {}
}
