#pragma once
#include "GameCore/Reporting/Notification/CommemorationAvailable.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline CommemorationAvailable::CommemorationAvailable() : Instance(Notifications::Types::NOTIFICATION_COMMEMORATION_AVAILABLE) {}
}
