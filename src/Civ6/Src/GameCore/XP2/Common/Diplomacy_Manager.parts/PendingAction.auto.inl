#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/PendingAction.hpp"
namespace GameCore::Diplomacy {
inline PlayerTypes PendingAction::GetFromPlayer() const { return m_eFromPlayer; }
}
namespace GameCore::Diplomacy {
inline PlayerTypes PendingAction::GetToPlayer() const { return m_eToPlayer; }
}
namespace GameCore::Diplomacy {
inline uint PendingAction::GetType() const { return m_uiType; }
}
namespace GameCore::Diplomacy {
inline PendingAction::PendingAction(uint uiType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : m_uiType(uiType), m_eFromPlayer(eFromPlayer), m_eToPlayer(eToPlayer) {}
}
