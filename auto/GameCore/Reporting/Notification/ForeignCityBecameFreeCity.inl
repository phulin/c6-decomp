#pragma once
#include "GameCore/Reporting/Notification/ForeignCityBecameFreeCity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline ForeignCityBecameFreeCity::ForeignCityBecameFreeCity() : Instance(Notifications::Types::NOTIFICATION_FOREIGN_CITY_BECAME_FREE_CITY) {}
}
