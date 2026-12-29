#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231f2f0
const char * Visibility::GetTypeName() const {
    return m_VisibilityType.c_str();
}

// Linux XP2 RVA 0x221f010
GameCore::Definition::Visibility * VisibilityCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2277750
    auto* row = new Visibility();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetIsRevealAgendas(query->GetBool(2));
    row->SetVisibilityType(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.parts/Visibility.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221efb0
void Visibility::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x221efd0
void Visibility::SetVisibilityType(const char * visibilityType) {
    if (visibilityType) {
        m_VisibilityType = visibilityType;
        m_VisibilityTypeHash = GameCore::Utilities::MakeHash(visibilityType);
    } else {
        m_VisibilityType.Empty();
        m_VisibilityTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221f0d0
const char * VisibilityCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Visibilities";
}

// Linux XP2 RVA 0x221f0e0
const char * VisibilityCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, RevealAgendas, VisibilityType FROM Visibilities ORDER BY rowid";
}

} // namespace GameCore::Definition
