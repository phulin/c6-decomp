#pragma once
#include "GameCore/Reporting/Notification/CityRangeAttack.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline CityRangeAttack::CityRangeAttack() : Instance(Notifications::Types::NOTIFICATION_CITY_RANGE_ATTACK) {}
}
