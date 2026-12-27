#pragma once

#include "Libraries.hpp"

#include "GameCore/Reporting/Notification/Manager.hpp"

namespace GameCore::XP2::Reporting::Notification {

class Manager : public GameCore::Reporting::Notification::Manager {
public:
    // XP2 declaration 0x2d7bbf0
    static GameCore::XP2::Reporting::Notification::Manager * CreateComponent();
    // XP2 declaration 0x2d7bc60
    Manager() = default;
    // XP2 declaration 0x2d7bc80
    virtual void RegisterNotifications();
    // XP2 declaration 0x2d7bd50
    virtual void UnregisterNotifications();
};

} // namespace GameCore::XP2::Reporting::Notification
