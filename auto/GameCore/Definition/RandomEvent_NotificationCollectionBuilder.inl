#pragma once
#include "GameCore/Definition/RandomEvent_NotificationCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * RandomEvent_NotificationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Notifications";
}
}
namespace GameCore::Definition {
inline const char * RandomEvent_NotificationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CompilationRadius, MaxTurn, MinTurn, NotificationType, RandomEventType, Summary, Title"
           " FROM RandomEvent_Notifications ORDER BY rowid";
}
}
