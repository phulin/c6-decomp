#pragma once
#include "GameCore/Definition/CalendarCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * CalendarCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Calendars";
}
}
namespace GameCore::Definition {
inline const char * CalendarCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CalendarType, Description FROM Calendars ORDER BY rowid";
}
}
