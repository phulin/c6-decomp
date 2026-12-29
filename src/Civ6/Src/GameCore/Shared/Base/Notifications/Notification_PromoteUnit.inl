#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_PromoteUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
namespace GameCore::Reporting::Notification {
inline PromoteUnit::PromoteUnit() : Instance(Notifications::Types::NOTIFICATION_UNIT_PROMOTION_AVAILABLE) {}
}
