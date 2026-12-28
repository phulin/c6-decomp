#pragma once
#include "GameCore/Reporting/Notification/GovernorAppointment.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Reporting::Notification {
inline GovernorAppointment::GovernorAppointment() : Instance(Notifications::Types::NOTIFICATION_GOVERNOR_APPOINTMENT_AVAILABLE) {}
}
