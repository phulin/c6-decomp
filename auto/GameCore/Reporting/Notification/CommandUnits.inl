#pragma once
#include "GameCore/Reporting/Notification/CommandUnits.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline CommandUnits::CommandUnits() : Instance(Notifications::Types::NOTIFICATION_COMMAND_UNITS) {}
}
