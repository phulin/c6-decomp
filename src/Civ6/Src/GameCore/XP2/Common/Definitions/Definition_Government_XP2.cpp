#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c3a0
const char * Government_XP2::GetTypeName() const {
    return m_GovernmentType.c_str();
}

// Linux XP2 RVA 0x21fb320
GameCore::Definition::Government_XP2 * Government_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22367f0
    auto* row = new Government_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFavor(query->GetInt(1));
    row->SetGovernmentType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_XP2.parts/Government_XP2.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb2e0
void Government_XP2::SetGovernmentType(const char * governmentType) {
    if (governmentType) {
        m_GovernmentType = governmentType;
        m_GovernmentTypeHash = GameCore::Utilities::MakeHash(governmentType);
    } else {
        m_GovernmentType.Empty();
        m_GovernmentTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fb3c0
const char * Government_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Governments_XP2";
}

// Linux XP2 RVA 0x21fb3d0
const char * Government_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Favor, GovernmentType FROM Governments_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
