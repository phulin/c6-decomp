#include "GameCore/Player/NotificationID.hpp"
#include "au/GameCore/Player/NotificationID.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2ab70f0
NotificationID::NotificationID() {
    m_eType = PLAYER_NOTIFICATION;
}

// Linux XP2 RVA 0x2cd10c0
NotificationID::NotificationID(GameCore::PlayerTypes playerID, uint objectID)
    : ComponentID(playerID, objectID, PLAYER_NOTIFICATION) {}

} // namespace GameCore::Player
