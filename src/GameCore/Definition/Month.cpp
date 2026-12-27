#include "String/BasicT.inl"
#include "GameCore/Definition/Month.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Month.cpp.h"







namespace GameCore::Definition {



// Linux XP2 RVA 0x2203400
void Month::SetMonthType(const char * monthType) {
    if (monthType) {
        m_MonthType = monthType;
        m_MonthTypeHash = GameCore::Utilities::MakeHash(monthType);
    } else {
        m_MonthType.Empty();
        m_MonthTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231d0c0
const char * Month::GetTypeName() const {
    return m_MonthType.c_str();
}

// Linux XP2 RVA 0x29651a0
const char * Month::GetDescription() const {
    return m_Description.c_str();
}



} // namespace GameCore::Definition
