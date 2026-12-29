#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_CivicDiscovered.h"
namespace GameCore::Reporting::Notification {
inline CivicDiscovered::CivicDiscovered() : Instance(Notifications::Types::NOTIFICATION_CIVIC_DISCOVERED) {}
}
