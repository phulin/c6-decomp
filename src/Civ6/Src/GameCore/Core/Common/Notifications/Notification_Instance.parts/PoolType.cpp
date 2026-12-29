#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "au/GameCore/Reporting/Notification/PoolType.cpp.h"

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d2e670
void PoolType::Clear() {
    for (auto it = begin(); it != end(); ++it) delete *it;
    clear();
}

} // namespace GameCore::Reporting::Notification
