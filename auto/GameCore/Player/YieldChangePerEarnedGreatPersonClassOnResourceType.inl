#pragma once
#include "GameCore/Player/YieldChangePerEarnedGreatPersonClassOnResourceType.hpp"
namespace GameCore::Player {
inline YieldChangePerEarnedGreatPersonClassOnResourceType::YieldChangePerEarnedGreatPersonClassOnResourceType()
    : m_eYield(YieldTypes(-1)),
      m_eGreatPersonClass(GreatPersonClassTypes(-1)),
      m_eResource(ResourceTypes(-1)),
      m_iAmount(0) {}
}
