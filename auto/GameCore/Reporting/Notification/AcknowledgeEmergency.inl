#pragma once
#include "GameCore/Reporting/Notification/AcknowledgeEmergency.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline AcknowledgeEmergency::AcknowledgeEmergency() : Instance(Notifications::Types::NOTIFICATION_EMERGENCY_NEEDS_ATTENTION) {}
}
