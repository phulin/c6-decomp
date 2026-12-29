#pragma once
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDeal.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
namespace GameCore::Diplomacy::Deal {
inline WorkingDeal::WorkingDeal()
    : m_eOtherPlayer(PlayerTypes::NO_PLAYER) {}
}
namespace GameCore::Diplomacy::Deal {
inline WorkingDeal::WorkingDeal(WorkingDeal && rhs)
    : m_eOtherPlayer(rhs.m_eOtherPlayer) {
    m_pDeal[0] = std::move(rhs.m_pDeal[0]);
    m_pDeal[1] = std::move(rhs.m_pDeal[1]);
}
}
namespace GameCore::Diplomacy::Deal {
inline WorkingDeal& WorkingDeal::operator=(WorkingDeal && rhs) {
    m_eOtherPlayer = rhs.m_eOtherPlayer;
    m_pDeal[0] = std::move(rhs.m_pDeal[0]);
    m_pDeal[1] = std::move(rhs.m_pDeal[1]);
    return *this;
}
}
