#include "GameCore/Diplomacy/Deal/WorkingDeal.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "au/GameCore/Diplomacy/Deal/WorkingDeal.cpp.h"

namespace GameCore::Diplomacy::Deal {

// Linux XP2 RVA 0x2c76320
WorkingDeal::WorkingDeal()
    : m_eOtherPlayer(PlayerTypes::NO_PLAYER) {}

// Linux XP2 RVA 0x2c76ab0
WorkingDeal::WorkingDeal(WorkingDeal && rhs)
    : m_eOtherPlayer(rhs.m_eOtherPlayer) {
    m_pDeal[0] = std::move(rhs.m_pDeal[0]);
    m_pDeal[1] = std::move(rhs.m_pDeal[1]);
}

// Linux XP2 RVA 0x2c76940
WorkingDeal& WorkingDeal::operator=(WorkingDeal && rhs) {
    m_eOtherPlayer = rhs.m_eOtherPlayer;
    m_pDeal[0] = std::move(rhs.m_pDeal[0]);
    m_pDeal[1] = std::move(rhs.m_pDeal[1]);
    return *this;
}

} // namespace GameCore::Diplomacy::Deal
