#include "GameCore/Player/NotificationID.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2722e30
NotificationID::NotificationID(const NotificationID&) = default;

// Linux XP2 RVA 0x2ab70f0
NotificationID::NotificationID() {
    m_eType = PLAYER_NOTIFICATION;
}

// Linux XP2 RVA 0x2cd10c0
NotificationID::NotificationID(PlayerTypes playerID, unsigned int objectID)
    : ComponentID(playerID, objectID, PLAYER_NOTIFICATION) {}

// Linux XP2 RVA 0x2d2e8a0
NotificationID& NotificationID::operator=(const NotificationID&) = default;

} // namespace GameCore::Player
