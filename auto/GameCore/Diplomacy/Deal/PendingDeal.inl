#pragma once
#include "GameCore/Diplomacy/Deal/PendingDeal.hpp"
namespace GameCore::Diplomacy::Deal {
inline PlayerTypes PendingDeal::GetFromPlayer() const { return m_eFromPlayer; }
}
namespace GameCore::Diplomacy::Deal {
inline PlayerTypes PendingDeal::GetToPlayer() const { return m_eToPlayer; }
}
namespace GameCore::Diplomacy::Deal {
inline PendingDeal::PendingDeal(PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : m_eFromPlayer(eFromPlayer), m_eToPlayer(eToPlayer) {}
}
