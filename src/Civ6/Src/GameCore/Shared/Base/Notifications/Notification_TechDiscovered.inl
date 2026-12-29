#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_TechDiscovered.h"
namespace GameCore::Reporting::Notification {
inline TechDiscovered::TechDiscovered() : Instance(Notifications::Types::NOTIFICATION_TECH_DISCOVERED) {}
}
