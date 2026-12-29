#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_CommandUnits.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline CommandUnits::CommandUnits() : Instance(Notifications::Types::NOTIFICATION_COMMAND_UNITS) {}
}
