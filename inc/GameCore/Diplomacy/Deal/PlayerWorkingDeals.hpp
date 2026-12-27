#pragma once

#include "Libraries.hpp"

#include "GameCore/Diplomacy/Deal/WorkingDeal.hpp"
#include "GameCore/Diplomacy/Deal/WorkingDealArray.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Diplomacy::Deal {

struct PlayerWorkingDeals {
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Diplomacy::Deal::WorkingDealArray m_aDeals;
    // XP2 declaration 0x2c763d0
    PlayerWorkingDeals();
};

} // namespace GameCore::Diplomacy::Deal
