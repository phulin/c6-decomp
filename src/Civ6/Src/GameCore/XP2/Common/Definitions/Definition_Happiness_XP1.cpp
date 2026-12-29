#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness_XP1.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c9d0
const char * Happiness_XP1::GetTypeName() const {
    return m_HappinessType.c_str();
}

// Linux XP2 RVA 0x21fe6c0
GameCore::Definition::Happiness_XP1 * Happiness_XP1CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22398c0
    auto* row = new Happiness_XP1();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetHappinessType(query->GetText(1));
    row->SetIdentityPerTurnChange(query->GetInt(2));
    return row;
}

// Linux XP2 RVA 0x21fe680
void Happiness_XP1::SetHappinessType(const char * happinessType) {
    if (happinessType) {
        m_HappinessType = happinessType;
        m_HappinessTypeHash = GameCore::Utilities::MakeHash(happinessType);
    } else {
        m_HappinessType.Empty();
        m_HappinessTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fe760
const char * Happiness_XP1CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Happinesses_XP1";
}

// Linux XP2 RVA 0x21fe770
const char * Happiness_XP1CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, HappinessType, IdentityPerTurnChange FROM Happinesses_XP1 ORDER BY rowid";
}

} // namespace GameCore::Definition
