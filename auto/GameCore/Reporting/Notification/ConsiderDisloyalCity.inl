#pragma once
#include "GameCore/Reporting/Notification/ConsiderDisloyalCity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline ConsiderDisloyalCity::ConsiderDisloyalCity() : Instance(Notifications::Types::NOTIFICATION_CONSIDER_DISLOYAL_CITY) {}
}
