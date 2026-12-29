#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_GovernorOpportunity.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline GovernorOpportunity::GovernorOpportunity() : Instance(Notifications::Types::NOTIFICATION_GOVERNOR_OPPORTUNITY_AVAILABLE) {}
}
