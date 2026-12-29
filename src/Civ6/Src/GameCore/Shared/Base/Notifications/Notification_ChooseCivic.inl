#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline ChooseCivic::ChooseCivic() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_CIVIC) {}
}
