#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationCitizenName.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21efcd0
GameCore::Definition::CivilizationCitizenName * CivilizationCitizenNameCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222a420
    auto* row = new CivilizationCitizenName();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCitizenName(query->GetText(1));
    row->SetCivilizationType(query->GetText(2));
    row->SetIsFemale(query->GetBool(3));
    row->SetIsModern(query->GetBool(4));
    return row;
}

// Linux XP2 RVA 0x21efc90
void CivilizationCitizenName::SetCitizenName(const char * citizenName) {
    if (citizenName) {
        m_CitizenName = citizenName;
    } else {
        m_CitizenName.Empty();
    }
}

// Linux XP2 RVA 0x21efcb0
void CivilizationCitizenName::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}

// Linux XP2 RVA 0x21efdb0
const char * CivilizationCitizenNameCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CivilizationCitizenNames";
}

// Linux XP2 RVA 0x21efdc0
const char * CivilizationCitizenNameCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CitizenName, CivilizationType, Female, Modern FROM CivilizationCitizenNames ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
