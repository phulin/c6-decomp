#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseCityProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline ChooseCityProduction::ChooseCityProduction() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_CITY_PRODUCTION) {}
}
