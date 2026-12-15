#include "GameCore/Definition/Calendar.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eebc0
void Calendar::SetCalendarType(const char* calendarType) {
    m_CalendarType = calendarType ? calendarType : "";
    m_CalendarTypeHash = calendarType ? GameCore::Utilities::MakeHash(calendarType) : 0;
}

// Linux XP2 RVA 0x21eec00
void Calendar::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x22283b0
Calendar::Calendar() = default;

// Linux XP2 RVA 0x2279870
// Linux XP2 RVA 0x22798a0
Calendar::~Calendar() = default;

// Linux XP2 RVA 0x231b1a0
void Calendar::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b1d0
const char* Calendar::GetTypeName() const {
    return m_CalendarType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2228410
    void Calendar::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b4b70
    void Calendar::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22b50a0
    [[nodiscard]] std::uint32_t Calendar::GetTypeHash() const { return m_CalendarTypeHash; }

}
