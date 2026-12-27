#pragma once

#include "Libraries.hpp"

#include "GameCore/Diplomacy/Deal/DealArray.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Diplomacy::Deal {

struct PlayerDeals {
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Diplomacy::Deal::DealArray m_aDeals;
    // XP2 declaration 0x2c75cb0
    PlayerDeals();
};

} // namespace GameCore::Diplomacy::Deal
