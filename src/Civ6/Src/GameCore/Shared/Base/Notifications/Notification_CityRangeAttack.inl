#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_CityRangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline CityRangeAttack::CityRangeAttack() : Instance(Notifications::Types::NOTIFICATION_CITY_RANGE_ATTACK) {}
}
