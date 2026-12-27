#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"
#include "au/GameCore/Reporting/Notification/PoolType.cpp.h"

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d2e670
void PoolType::Clear() {
    for (auto it = begin(); it != end(); ++it) delete *it;
    clear();
}

} // namespace GameCore::Reporting::Notification
