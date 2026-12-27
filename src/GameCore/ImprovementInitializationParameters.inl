#pragma once

#include "GameCore/ImprovementInitializationParameters.hpp"

namespace GameCore {

// Linux XP2 RVA 0x28bcf70
inline ImprovementInitializationParameters::ImprovementInitializationParameters()
    : m_eType(static_cast<decltype(m_eType)>(-1)), m_eBuilder(static_cast<decltype(m_eBuilder)>(-1)), m_eDirection(static_cast<decltype(m_eDirection)>(-1)), m_bFromCityTransfer(false) {}

} // namespace GameCore
