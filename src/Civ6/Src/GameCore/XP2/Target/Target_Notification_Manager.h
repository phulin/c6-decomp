#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"

namespace GameCore::XP2::Reporting::Notification {

class Manager : public GameCore::Reporting::Notification::Manager {
public:
    // XP2 declaration 0x2d7bbf0
    static GameCore::XP2::Reporting::Notification::Manager * CreateComponent();
    // XP2 declaration 0x2d7bc60
    Manager();
    // XP2 declaration 0x2d7bc80
    virtual void RegisterNotifications();
    // XP2 declaration 0x2d7bd50
    virtual void UnregisterNotifications();
};

} // namespace GameCore::XP2::Reporting::Notification

#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
namespace GameCore::XP2::Reporting::Notification {
inline Manager::Manager() = default;
}
