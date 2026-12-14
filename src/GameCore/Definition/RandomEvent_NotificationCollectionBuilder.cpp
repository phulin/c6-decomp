#include "GameCore/Definition/RandomEvent_NotificationCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/random_event_notification.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209590
RandomEvent_Notification* RandomEvent_NotificationCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<RandomEvent_Notification>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCompilationRadius(query->ColumnType(1) == Database::Null ? std::nullopt : std::optional{query->GetInt(1)});
    row->SetMaxTurn(query->ColumnType(2) == Database::Null ? std::nullopt : std::optional{query->GetInt(2)});
    row->SetMinTurn(query->ColumnType(3) == Database::Null ? std::nullopt : std::optional{query->GetInt(3)});
    row->SetNotificationType(query->GetText(4));
    row->SetRandomEventType(query->GetText(5));
    row->SetSummary(query->GetText(6));
    row->SetTitle(query->GetText(7));
    return row.release();
}

// Linux XP2 RVA 0x22097a0
const char* RandomEvent_NotificationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Notifications";
}

// Linux XP2 RVA 0x22097b0
const char* RandomEvent_NotificationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CompilationRadius, MaxTurn, MinTurn, NotificationType, RandomEventType, Summary, Title"
           " FROM RandomEvent_Notifications ORDER BY rowid";
}

} // namespace GameCore::Definition
