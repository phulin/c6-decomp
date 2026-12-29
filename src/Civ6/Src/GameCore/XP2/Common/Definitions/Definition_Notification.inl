#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Notification.h"
namespace GameCore::Definition {
inline const char * NotificationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Notifications";
}
}
namespace GameCore::Definition {
inline const char * NotificationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AutoActivate, AutoNotify, ExpiresEndOfNextTurn, ExpiresEndOfTurn, GroupType, Icon, "
           "Message, NotificationType, SeverityType, ShowIconSinglePlayer, SubType, Summary, VisibleInUI FROM "
           "Notifications ORDER BY rowid";
}
}
