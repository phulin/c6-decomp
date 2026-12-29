#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22027a0
GameCore::Definition::MinorCivBonus * MinorCivBonusCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223ecc0
    auto* row = new MinorCivBonus();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetMinorCivBonusType(query->GetText(1));
    row->SetName(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2202740
void MinorCivBonus::SetMinorCivBonusType(const char * minorCivBonusType) {
    if (minorCivBonusType) {
        m_MinorCivBonusType = minorCivBonusType;
        m_MinorCivBonusTypeHash = GameCore::Utilities::MakeHash(minorCivBonusType);
    } else {
        m_MinorCivBonusType.Empty();
        m_MinorCivBonusTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2202780
void MinorCivBonus::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x2202840
const char * MinorCivBonusCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MinorCivBonuses";
}

// Linux XP2 RVA 0x2202850
const char * MinorCivBonusCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, MinorCivBonusType, Name FROM MinorCivBonuses ORDER BY rowid";
}

} // namespace GameCore::Definition
