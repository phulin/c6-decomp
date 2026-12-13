#pragma once

#if 0 // XP2 scaffold
// GameCore::XP2::Reporting::Notification::Manager
namespace GameCore::XP2::Reporting::Notification {
class Manager : public GameCore::Reporting::Notification::Manager {
public:
    // XP2 declaration 0x2d7be20
    virtual ~Manager();  // virtual slot 0
    // XP2 declaration 0x2d7bbf0
    static GameCore::XP2::Reporting::Notification::Manager * CreateComponent();
    // XP2 declaration 0x2d7bc60
    Manager();
    // XP2 declaration 0x2d7bc80
    virtual void RegisterNotifications();  // virtual slot 11
    // XP2 declaration 0x2d7bd50
    virtual void UnregisterNotifications();  // virtual slot 12
};
}
#endif // XP2 scaffold
