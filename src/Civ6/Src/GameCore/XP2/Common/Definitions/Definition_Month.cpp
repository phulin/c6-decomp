#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Month.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Month.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231d0c0
const char * Month::GetTypeName() const {
    return m_MonthType.c_str();
}

// Linux XP2 RVA 0x29651a0
const char * Month::GetDescription() const {
    return m_Description.c_str();
}

// Linux XP2 RVA 0x2203440
GameCore::Definition::Month * MonthCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223f480
    auto* row = new Month();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->GetText(1));
    row->SetMonthType(query->GetText(2));
    return row;
}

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

// Linux XP2 RVA 0x22034e0
const char * MonthCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Months";
}

// Linux XP2 RVA 0x22034f0
const char * MonthCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, MonthType FROM Months ORDER BY rowid";
}

} // namespace GameCore::Definition
