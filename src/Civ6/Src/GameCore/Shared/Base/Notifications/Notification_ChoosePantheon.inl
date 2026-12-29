#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChoosePantheon.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline ChoosePantheon::ChoosePantheon() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_PANTHEON) {}
}
