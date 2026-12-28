#pragma once
#include "GameCore/Reporting/Notification/EmergencyHappenings.hpp"
namespace GameCore::Reporting::Notification {
inline EmergencyHappenings::EmergencyHappenings() : Instance(Notifications::Types::NOTIFICATION_DEFAULT) {}
}
