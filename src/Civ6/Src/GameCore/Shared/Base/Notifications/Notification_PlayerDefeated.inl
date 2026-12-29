#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_PlayerDefeated.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline PlayerDefeated::PlayerDefeated() : Instance(Notifications::Types::NOTIFICATION_PLAYER_DEFEATED) {}
}
