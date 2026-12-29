#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDeal.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDealArray.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Diplomacy::Deal {

struct PlayerWorkingDeals {
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Diplomacy::Deal::WorkingDealArray m_aDeals;
    // XP2 declaration 0x2c763d0
    PlayerWorkingDeals();
};

} // namespace GameCore::Diplomacy::Deal
