#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"

namespace GameCore::XP2::Reporting::Notification {

class Manager : public GameCore::Reporting::Notification::Manager {
public:
    static std::unique_ptr<Manager> CreateComponent();
    Manager();
    ~Manager() override;
    void RegisterNotifications() override;
    void UnregisterNotifications() override;
};

} // namespace GameCore::XP2::Reporting::Notification
