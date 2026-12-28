#pragma once
#include "GameCore/Reporting/Notification/ChooseEscapeRoute.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline ChooseEscapeRoute::ChooseEscapeRoute() : Instance(Notifications::Types::NOTIFICATION_SPY_CHOOSE_ESCAPE_ROUTE) {}
}
