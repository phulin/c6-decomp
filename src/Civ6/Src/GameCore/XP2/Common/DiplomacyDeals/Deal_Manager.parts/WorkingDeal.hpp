#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Diplomacy::Deal {

struct WorkingDeal {
    GameCore::PlayerTypes m_eOtherPlayer;
    GameCore::Diplomacy::Deal::DealRef m_pDeal[2];
    // XP2 declaration 0x2c76320
    WorkingDeal();
    WorkingDeal(const GameCore::Diplomacy::Deal::WorkingDeal &);
    // XP2 declaration 0x2c76ab0
    WorkingDeal(GameCore::Diplomacy::Deal::WorkingDeal && rhs);
    // XP2 declaration 0x2c76940
    GameCore::Diplomacy::Deal::WorkingDeal & operator=(GameCore::Diplomacy::Deal::WorkingDeal && rhs);
    GameCore::Diplomacy::Deal::WorkingDeal & operator=(const GameCore::Diplomacy::Deal::WorkingDeal &);
};

} // namespace GameCore::Diplomacy::Deal
