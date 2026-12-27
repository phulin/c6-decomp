#pragma once
#include "GameCore/ImprovementInitializationParameters.hpp"
namespace GameCore {
inline ImprovementInitializationParameters::ImprovementInitializationParameters(ImprovementTypes eType)
    : m_eType(eType), m_eBuilder(static_cast<decltype(m_eBuilder)>(-1)), m_eDirection(static_cast<decltype(m_eDirection)>(-1)), m_bFromCityTransfer(false) {}
}
namespace GameCore {
inline ImprovementInitializationParameters::ImprovementInitializationParameters(
    ImprovementTypes eType, PlayerTypes eBuilder, DirectionTypes eDirection, bool bFromCityTransfer)
    : m_eType(eType), m_eBuilder(eBuilder), m_eDirection(eDirection),
      m_bFromCityTransfer(bFromCityTransfer) {}
}
