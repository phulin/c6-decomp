#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline GovernorPromotionNotification::GovernorPromotionNotification() : Instance(Notifications::Types::NOTIFICATION_GOVERNOR_PROMOTION_AVAILABLE) {}
}
