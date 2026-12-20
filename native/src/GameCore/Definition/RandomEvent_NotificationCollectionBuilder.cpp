#include "GameCore/Definition/RandomEvent_NotificationCollectionBuilder.hpp"
#include "GameCore/Definition/RandomEvent_Notification.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22097a0
const char * RandomEvent_NotificationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Notifications";
}

// Linux XP2 RVA 0x22097b0
const char * RandomEvent_NotificationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CompilationRadius, MaxTurn, MinTurn, NotificationType, RandomEventType, Summary, Title"
           " FROM RandomEvent_Notifications ORDER BY rowid";
}

} // namespace GameCore::Definition
