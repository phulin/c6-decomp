#pragma once
#include "GameCore/Player/YieldChangePerEarnedGreatPersonClassOnResourceType.hpp"
namespace GameCore::Player {
inline YieldChangePerEarnedGreatPersonClassOnResourceType::YieldChangePerEarnedGreatPersonClassOnResourceType()
    : m_eYield(YieldTypes(-1)),
      m_eGreatPersonClass(GreatPersonClassTypes(-1)),
      m_eResource(ResourceTypes(-1)),
      m_iAmount(0) {}
}
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString YieldChangePerEarnedGreatPersonClassOnResourceType::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eYield=%i, m_eGreatPersonClass=%i, m_eResource=%i, m_iAmount=%i",
        m_eYield, m_eGreatPersonClass, m_eResource, m_iAmount);
    return text;
}
}
