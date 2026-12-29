#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231f350
const char * Visibility_XP2::GetTypeName() const {
    return m_VisibilityType.c_str();
}

// Linux XP2 RVA 0x221f130
GameCore::Definition::Visibility_XP2 * Visibility_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22777d0
    auto* row = new Visibility_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsEspionageViewAll(query->GetBool(1));
    row->SetIsEspionageViewCapital(query->GetBool(2));
    row->SetVisibilityType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x221f0f0
void Visibility_XP2::SetVisibilityType(const char * visibilityType) {
    if (visibilityType) {
        m_VisibilityType = visibilityType;
        m_VisibilityTypeHash = GameCore::Utilities::MakeHash(visibilityType);
    } else {
        m_VisibilityType.Empty();
        m_VisibilityTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221f1f0
const char * Visibility_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Visibilities_XP2";
}

// Linux XP2 RVA 0x221f200
const char * Visibility_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, EspionageViewAll, EspionageViewCapital, VisibilityType FROM Visibilities_XP2 ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
