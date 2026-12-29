#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Notifications/Notification_ConsiderCongress.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline ConsiderCongress::ConsiderCongress() : Instance(Notifications::Types::NOTIFICATION_WORLD_CONGRESS_SPECIAL_SESSION_BLOCKING) {}
}
