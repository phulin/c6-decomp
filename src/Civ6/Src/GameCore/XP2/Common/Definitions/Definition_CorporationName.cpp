#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CorporationName.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

namespace GameCore::Definition {

GameCore::Definition::CorporationName * CorporationNameCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222b4a0
    auto* row = new CorporationName();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetID(query->GetInt(1));
    row->SetNameType(query->GetText(2));
    row->SetTextKey(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21f1a30
void CorporationName::SetNameType(const char * nameType) {
    if (nameType) {
        m_NameType = nameType;
    } else {
        m_NameType.Empty();
    }
}

// Linux XP2 RVA 0x21f1a50
void CorporationName::SetTextKey(const char * textKey) {
    if (textKey) {
        m_TextKey = textKey;
    } else {
        m_TextKey.Empty();
    }
}

// Linux XP2 RVA 0x21f1b30
const char * CorporationNameCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CorporationNames";
}

// Linux XP2 RVA 0x21f1b40
const char * CorporationNameCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ID, NameType, TextKey FROM CorporationNames ORDER BY rowid";
}

} // namespace GameCore::Definition
