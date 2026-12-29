#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_ForeignCityBecameFreeCity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline ForeignCityBecameFreeCity::ForeignCityBecameFreeCity() : Instance(Notifications::Types::NOTIFICATION_FOREIGN_CITY_BECAME_FREE_CITY) {}
}
