#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Diplomacy {

struct PendingAction {
    uint m_uiType;
    GameCore::PlayerTypes m_eFromPlayer;
    GameCore::PlayerTypes m_eToPlayer;
    PendingAction();
    // XP2 declaration 0x29151b0
    PendingAction(uint uiType, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x29151f0
    GameCore::PlayerTypes GetFromPlayer() const;
    // XP2 declaration 0x2915200
    GameCore::PlayerTypes GetToPlayer() const;
    // XP2 declaration 0x29151e0
    uint GetType() const;
};

} // namespace GameCore::Diplomacy
