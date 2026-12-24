#include "GameCore/Diplomacy/Deal/PendingDeal.hpp"

namespace GameCore::Diplomacy::Deal {

// Linux XP2 RVA 0x2c760b0
PlayerTypes PendingDeal::GetFromPlayer() const { return m_eFromPlayer; }

// Linux XP2 RVA 0x2c760c0
PlayerTypes PendingDeal::GetToPlayer() const { return m_eToPlayer; }

// Linux XP2 RVA 0x2c760d0
PendingDeal::PendingDeal(PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : m_eFromPlayer(eFromPlayer), m_eToPlayer(eToPlayer) {}

} // namespace GameCore::Diplomacy::Deal
