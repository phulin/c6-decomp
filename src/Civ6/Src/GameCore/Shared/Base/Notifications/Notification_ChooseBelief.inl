#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseBelief.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline ChooseBelief::ChooseBelief() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_BELIEF) {}
}
