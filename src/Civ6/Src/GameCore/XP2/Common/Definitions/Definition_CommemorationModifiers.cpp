#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationModifiers.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f04d0
GameCore::Definition::CommemorationModifiers * CommemorationModifiersCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222a920
    auto* row = new CommemorationModifiers();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCommemorationType(query->GetText(1));
    row->SetModifierId(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21f0490
void CommemorationModifiers::SetCommemorationType(const char * commemorationType) {
    if (commemorationType) {
        m_CommemorationType = commemorationType;
    } else {
        m_CommemorationType.Empty();
    }
}

// Linux XP2 RVA 0x21f04b0
void CommemorationModifiers::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
    } else {
        m_ModifierId.Empty();
    }
}

// Linux XP2 RVA 0x21f0570
const char * CommemorationModifiersCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CommemorationModifiers";
}

// Linux XP2 RVA 0x21f0580
const char * CommemorationModifiersCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CommemorationType, ModifierId FROM CommemorationModifiers ORDER BY rowid";
}

} // namespace GameCore::Definition
