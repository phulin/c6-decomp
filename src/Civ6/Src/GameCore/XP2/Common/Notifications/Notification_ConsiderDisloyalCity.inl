#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_ConsiderDisloyalCity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline ConsiderDisloyalCity::ConsiderDisloyalCity() : Instance(Notifications::Types::NOTIFICATION_CONSIDER_DISLOYAL_CITY) {}
}
