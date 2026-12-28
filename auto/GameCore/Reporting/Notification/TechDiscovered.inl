#pragma once
#include "GameCore/Reporting/Notification/TechDiscovered.hpp"
namespace GameCore::Reporting::Notification {
inline TechDiscovered::TechDiscovered() : Instance(Notifications::Types::NOTIFICATION_TECH_DISCOVERED) {}
}
