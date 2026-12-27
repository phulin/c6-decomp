#pragma once
#include "GameCore/Reporting/Notification/GovernorIdleNotification.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
namespace GameCore::Reporting::Notification {
inline void GovernorIdleNotification::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_GOVERNOR_IDLE, &Create);
}
}
