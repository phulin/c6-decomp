#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ConsiderGovernmentChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline ConsiderGovernmentChange::ConsiderGovernmentChange() : Instance(Notifications::Types::NOTIFICATION_CONSIDER_GOVERNMENT_CHANGE) {}
}
