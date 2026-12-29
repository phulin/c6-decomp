#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ConsiderRazeCity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline ConsiderRazeCity::ConsiderRazeCity() : Instance(Notifications::Types::NOTIFICATION_CONSIDER_RAZE_CITY) {}
}
