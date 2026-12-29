#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor_XP2.parts/Governor_XP2.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c530
const char * Governor_XP2::GetTypeName() const {
    return m_GovernorType.c_str();
}

// Linux XP2 RVA 0x21fc140
GameCore::Definition::Governor_XP2 * Governor_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2237640
    auto* row = new Governor_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAssignToMajor(query->GetBool(1));
    row->SetGovernorType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21fc100
void Governor_XP2::SetGovernorType(const char * governorType) {
    if (governorType) {
        m_GovernorType = governorType;
        m_GovernorTypeHash = GameCore::Utilities::MakeHash(governorType);
    } else {
        m_GovernorType.Empty();
        m_GovernorTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fc1e0
const char * Governor_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Governors_XP2";
}

// Linux XP2 RVA 0x21fc1f0
const char * Governor_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AssignToMajor, GovernorType FROM Governors_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
