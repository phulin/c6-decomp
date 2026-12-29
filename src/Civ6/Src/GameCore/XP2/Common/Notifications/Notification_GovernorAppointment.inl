#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_GovernorAppointment.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline GovernorAppointment::GovernorAppointment() : Instance(Notifications::Types::NOTIFICATION_GOVERNOR_APPOINTMENT_AVAILABLE) {}
}
