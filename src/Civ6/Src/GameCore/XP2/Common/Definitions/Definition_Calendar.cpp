#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Calendar.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eec00
void Calendar::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x231b1d0
const char * Calendar::GetTypeName() const {
    return m_CalendarType.c_str();
}

// Linux XP2 RVA 0x21eec60
GameCore::Definition::Calendar * CalendarCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22283b0
    auto* row = new Calendar();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCalendarType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(2));
    }
    return row;
}

// Linux XP2 RVA 0x21eebc0
void Calendar::SetCalendarType(const char * calendarType) {
    if (calendarType) {
        m_CalendarType = calendarType;
        m_CalendarTypeHash = GameCore::Utilities::MakeHash(calendarType);
    } else {
        m_CalendarType.Empty();
        m_CalendarTypeHash = 0;
    }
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
