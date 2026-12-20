#include "GameCore/Definition/CalendarCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Calendar.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eec60
GameCore::Definition::Calendar * CalendarCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Calendar>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCalendarType(query->GetText(1));
    row->SetDescription(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x21eed20
const char * CalendarCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Calendars";
}

// Linux XP2 RVA 0x21eed30
const char * CalendarCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CalendarType, Description FROM Calendars ORDER BY rowid";
}

} // namespace GameCore::Definition
