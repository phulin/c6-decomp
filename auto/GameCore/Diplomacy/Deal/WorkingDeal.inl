#pragma once
#include "GameCore/Diplomacy/Deal/WorkingDeal.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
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
