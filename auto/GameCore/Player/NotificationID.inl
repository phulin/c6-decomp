#pragma once
#include "GameCore/Player/NotificationID.hpp"
namespace GameCore::Player {
inline NotificationID::NotificationID() {
    m_eType = PLAYER_NOTIFICATION;
}
}
