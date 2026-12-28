#pragma once
#include "GameCore/Reporting/Notification/ChooseCityProduction.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline ChooseCityProduction::ChooseCityProduction() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_CITY_PRODUCTION) {}
}
