#pragma once

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2722d50
inline const PlayerNotifications::ListType & PlayerNotifications::GetList() const { return m_lstNotifications; }

} // namespace GameCore::Reporting::Notification
