#pragma once
#include "GameCore/Definition/NotificationCollectionBuilder.hpp"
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
