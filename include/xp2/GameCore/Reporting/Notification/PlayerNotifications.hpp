#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Reporting::Notification {

class PlayerNotifications {
public:
    // XP2 declaration 0x2d2fa80
    PlayerNotifications();
    // XP2 declaration 0x2d2fe90
    ~PlayerNotifications();
private:
    // XP2 declaration 0x2d312b0
    void RestoreVisualState();
    GameCore::PlayerTypes m_ePlayer;  // 0x0
    unsigned int m_uiNextID;  // 0x4
    xp2::Type<"GameCore::Reporting::Notification::PlayerNotifications::ListType"> m_lstNotifications;  // 0x8
};

} // namespace xp2::GameCore::Reporting::Notification
