#pragma once

#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Game/Instance.hpp"

namespace GameCore::Quests {

// Linux XP2 RVA 0x26a8d10
inline Game::Instance & Manager::EditParent() {
    return static_cast<Game::Instance&>(*m_pkParent);
}

} // namespace GameCore::Quests
