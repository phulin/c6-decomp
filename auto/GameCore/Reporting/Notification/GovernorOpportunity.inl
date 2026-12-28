#pragma once
#include "GameCore/Reporting/Notification/GovernorOpportunity.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline GovernorOpportunity::GovernorOpportunity() : Instance(Notifications::Types::NOTIFICATION_GOVERNOR_OPPORTUNITY_AVAILABLE) {}
}
