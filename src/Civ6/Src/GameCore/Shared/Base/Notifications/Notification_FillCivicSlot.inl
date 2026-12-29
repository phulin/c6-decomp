#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_FillCivicSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline FillCivicSlot::FillCivicSlot() : Instance(Notifications::Types::NOTIFICATION_FILL_CIVIC_SLOT) {}
}
