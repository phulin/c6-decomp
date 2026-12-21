#include "String/BasicT.inl"
#include "GameCore/Definition/Month.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x223f4e0
void GameCore::Definition::Month::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22e8020
void GameCore::Definition::Month::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22e8550
uint32 GameCore::Definition::Month::GetTypeHash() const {
    return m_MonthTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x22033e0
void Month::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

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

// Linux XP2 RVA 0x231d090
void Month::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d0c0
const char * Month::GetTypeName() const {
    return m_MonthType.c_str();
}

// Linux XP2 RVA 0x29651a0
const char * Month::GetDescription() const {
    return m_Description.c_str();
}

// Linux XP2 RVA 0x223f480
Month::Month() = default;

// Linux XP2 RVA 0x227e130
// Linux XP2 RVA 0x227e160
Month::~Month() = default;

} // namespace GameCore::Definition
