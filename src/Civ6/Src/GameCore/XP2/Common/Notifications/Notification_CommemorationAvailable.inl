#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_CommemorationAvailable.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline CommemorationAvailable::CommemorationAvailable() : Instance(Notifications::Types::NOTIFICATION_COMMEMORATION_AVAILABLE) {}
}
