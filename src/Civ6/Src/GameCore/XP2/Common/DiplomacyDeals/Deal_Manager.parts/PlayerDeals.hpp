#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Diplomacy::Deal {

struct PlayerDeals {
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Diplomacy::Deal::DealArray m_aDeals;
    // XP2 declaration 0x2c75cb0
    PlayerDeals();
};

} // namespace GameCore::Diplomacy::Deal
