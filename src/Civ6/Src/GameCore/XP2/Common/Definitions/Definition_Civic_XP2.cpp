#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic_XP2.parts/Civic_XP2.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic_XP2.parts/Civic_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic_XP2.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231b300
const char * Civic_XP2::GetTypeName() const {
    return m_CivicType.c_str();
}

// Linux XP2 RVA 0x21ef850
GameCore::Definition::Civic_XP2 * Civic_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22298e0
    auto* row = new Civic_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivicType(query->GetText(1));
    row->SetIsHiddenUntilPrereqComplete(query->GetBool(2));
    row->SetIsRandomPrereqs(query->GetBool(3));
    return row;
}

// Linux XP2 RVA 0x21ef810
void Civic_XP2::SetCivicType(const char * value) {
    if (value) {
        m_CivicType = value;
        m_CivicTypeHash = GameCore::Utilities::MakeHash(value);
    } else {
        m_CivicType.Empty();
        m_CivicTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ef910
const char * Civic_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Civics_XP2";
}

// Linux XP2 RVA 0x21ef920
const char * Civic_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivicType, HiddenUntilPrereqComplete, RandomPrereqs FROM Civics_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
