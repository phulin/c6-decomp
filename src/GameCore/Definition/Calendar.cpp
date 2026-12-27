#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Calendar.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Calendar.cpp.h"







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



// Linux XP2 RVA 0x231b1d0
const char * Calendar::GetTypeName() const {
    return m_CalendarType.c_str();
}



} // namespace GameCore::Definition
