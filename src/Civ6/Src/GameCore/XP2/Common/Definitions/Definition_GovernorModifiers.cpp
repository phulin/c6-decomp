#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorModifiers.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb880
GameCore::Definition::GovernorModifiers * GovernorModifiersCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2236c60
    auto* row = new GovernorModifiers();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGovernorType(query->GetText(1));
    row->SetModifierId(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21fb840
void GovernorModifiers::SetGovernorType(const char * governorType) {
    if (governorType) {
        m_GovernorType = governorType;
    } else {
        m_GovernorType.Empty();
    }
}

// Linux XP2 RVA 0x21fb860
void GovernorModifiers::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
    } else {
        m_ModifierId.Empty();
    }
}

// Linux XP2 RVA 0x21fb920
const char * GovernorModifiersCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorModifiers";
}

// Linux XP2 RVA 0x21fb930
const char * GovernorModifiersCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GovernorType, ModifierId FROM GovernorModifiers ORDER BY rowid";
}

} // namespace GameCore::Definition
