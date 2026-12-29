#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
namespace GameCore::Player {
inline NotificationID::NotificationID() {
    m_eType = PLAYER_NOTIFICATION;
}
}
namespace GameCore::Player {
inline NotificationID::NotificationID(GameCore::PlayerTypes playerID, uint objectID)
    : ComponentID(playerID, objectID, PLAYER_NOTIFICATION) {}
}
