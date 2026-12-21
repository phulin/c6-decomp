#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Calendar.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2228410
void GameCore::Definition::Calendar::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22b4b70
void GameCore::Definition::Calendar::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22b50a0
uint32 GameCore::Definition::Calendar::GetTypeHash() const {
    return m_CalendarTypeHash;
}

namespace GameCore::Definition {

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

// Linux XP2 RVA 0x21eec00
void Calendar::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x231b1a0
void Calendar::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b1d0
const char * Calendar::GetTypeName() const {
    return m_CalendarType.c_str();
}

// Linux XP2 RVA 0x22283b0
Calendar::Calendar() = default;

// Linux XP2 RVA 0x2279870
// Linux XP2 RVA 0x22798a0
Calendar::~Calendar() = default;

} // namespace GameCore::Definition
