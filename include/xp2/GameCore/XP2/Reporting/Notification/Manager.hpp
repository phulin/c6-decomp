#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Reporting/Notification/Manager.hpp"

namespace xp2::GameCore::XP2::Reporting::Notification {

class Manager : public GameCore::Reporting::Notification::Manager {
public:
    // XP2 declaration 0x2d7bbf0
    static GameCore::XP2::Reporting::Notification::Manager * CreateComponent();
    // XP2 declaration 0x2d7bc60
    Manager();
    // XP2 declaration 0x2d7bc80
    virtual void RegisterNotifications();
    // XP2 declaration 0x2d7be20
    virtual ~Manager();
};

} // namespace xp2::GameCore::XP2::Reporting::Notification
