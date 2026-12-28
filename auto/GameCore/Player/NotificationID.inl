#pragma once
#include "GameCore/Player/NotificationID.hpp"
namespace GameCore::Player {
inline NotificationID::NotificationID() {
    m_eType = PLAYER_NOTIFICATION;
}
}
namespace GameCore::Player {
inline NotificationID::NotificationID(GameCore::PlayerTypes playerID, uint objectID)
    : ComponentID(playerID, objectID, PLAYER_NOTIFICATION) {}
}
