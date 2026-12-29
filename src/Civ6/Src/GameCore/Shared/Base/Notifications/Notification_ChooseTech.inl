#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseTech.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline ChooseTech::ChooseTech() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_TECH) {}
}
