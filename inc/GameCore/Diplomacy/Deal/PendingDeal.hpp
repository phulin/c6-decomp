#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Diplomacy::Deal {

struct PendingDeal {
    GameCore::PlayerTypes m_eFromPlayer;
    GameCore::PlayerTypes m_eToPlayer;
    PendingDeal();
    // XP2 declaration 0x2c760d0
    PendingDeal(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x2c760b0
    GameCore::PlayerTypes GetFromPlayer() const;
    // XP2 declaration 0x2c760c0
    GameCore::PlayerTypes GetToPlayer() const;
};

} // namespace GameCore::Diplomacy::Deal
