#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

namespace GameCore::Quests {

// Linux XP2 RVA 0x26a8d10
inline Game::Instance & Manager::EditParent() {
    return static_cast<Game::Instance&>(*m_pkParent);
}

} // namespace GameCore::Quests
