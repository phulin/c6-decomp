#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_GiveInfluenceToken.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Reporting::Notification {
inline GiveInfluenceToken::GiveInfluenceToken() : Instance(Notifications::Types::NOTIFICATION_GIVE_INFLUENCE_TOKEN) {}
}
