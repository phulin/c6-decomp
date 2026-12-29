#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_AcknowledgeEmergency.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline AcknowledgeEmergency::AcknowledgeEmergency() : Instance(Notifications::Types::NOTIFICATION_EMERGENCY_NEEDS_ATTENTION) {}
}
