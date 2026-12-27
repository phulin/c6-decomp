#pragma once

#include "GameCore/AI/DiplomaticActionHandler.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x206d990
inline bool DiplomaticActionHandler::IsInitialized() const {
    return m_owner != static_cast<PlayerTypes>(-1) && m_opponent != static_cast<PlayerTypes>(-1);
}

} // namespace GameCore::AI
