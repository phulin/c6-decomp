#include "GameCore/Diplomacy/PendingAction.hpp"

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x29151f0
PlayerTypes PendingAction::GetFromPlayer() const { return m_eFromPlayer; }

// Linux XP2 RVA 0x2915200
PlayerTypes PendingAction::GetToPlayer() const { return m_eToPlayer; }

// Linux XP2 RVA 0x29151e0
uint PendingAction::GetType() const { return m_uiType; }

// Linux XP2 RVA 0x29151b0
PendingAction::PendingAction(uint uiType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : m_uiType(uiType), m_eFromPlayer(eFromPlayer), m_eToPlayer(eToPlayer) {}

} // namespace GameCore::Diplomacy
