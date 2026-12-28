#pragma once
#include "GameCore/Reporting/Notification/ChooseDragnetPriority.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline ChooseDragnetPriority::ChooseDragnetPriority() : Instance(Notifications::Types::NOTIFICATION_SPY_CHOOSE_DRAGNET_PRIORITY) {}
}
