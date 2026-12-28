#pragma once
#include "GameCore/Reporting/Notification/ConsiderRazeCity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline ConsiderRazeCity::ConsiderRazeCity() : Instance(Notifications::Types::NOTIFICATION_CONSIDER_RAZE_CITY) {}
}
