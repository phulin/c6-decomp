#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Calendar.h"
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
