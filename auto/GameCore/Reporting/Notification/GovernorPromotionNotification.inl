#pragma once
#include "GameCore/Reporting/Notification/GovernorPromotionNotification.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline GovernorPromotionNotification::GovernorPromotionNotification() : Instance(Notifications::Types::NOTIFICATION_GOVERNOR_PROMOTION_AVAILABLE) {}
}
