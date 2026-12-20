#include "GameCore/Definition/NotificationCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Notification.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204bb0
GameCore::Definition::Notification * NotificationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Notification>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAutoActivate(query->GetBool(1));
    row->SetIsAutoNotify(query->GetBool(2));
    row->SetIsExpiresEndOfNextTurn(query->GetBool(3));
    row->SetIsExpiresEndOfTurn(query->GetBool(4));
    row->SetGroupType(query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(5));
    row->SetIcon(query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(6));
    row->SetMessage(query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(7));
    row->SetNotificationType(query->GetText(8));
    row->SetSeverityType(query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(9));
    row->SetIsShowIconSinglePlayer(query->GetBool(10));
    row->SetSubType(query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(11));
    row->SetSummary(query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(12));
    row->SetIsVisibleInUI(query->GetBool(13));
    return row.release();
}

// Linux XP2 RVA 0x2204e60
const char * NotificationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Notifications";
}

// Linux XP2 RVA 0x2204e70
const char * NotificationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AutoActivate, AutoNotify, ExpiresEndOfNextTurn, ExpiresEndOfTurn, GroupType, Icon, "
           "Message, NotificationType, SeverityType, ShowIconSinglePlayer, SubType, Summary, VisibleInUI FROM "
           "Notifications ORDER BY rowid";
}

} // namespace GameCore::Definition
