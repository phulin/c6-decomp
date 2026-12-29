#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DeforestationLevel.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f2160
GameCore::Definition::DeforestationLevel * DeforestationLevelCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222b730
    auto* row = new DeforestationLevel();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDeforestationPointsPerTurn(query->GetInt(1));
    row->SetDeforestationType(query->GetText(2));
    row->SetDescription(query->GetText(3));
    row->SetMaxDeforestationPercent(query->GetInt(4));
    row->SetName(query->GetText(5));
    return row;
}

// Linux XP2 RVA 0x21f20e0
void DeforestationLevel::SetDeforestationType(const char * deforestationType) {
    if (deforestationType) {
        m_DeforestationType = deforestationType;
        m_DeforestationTypeHash = GameCore::Utilities::MakeHash(deforestationType);
    } else {
        m_DeforestationType.Empty();
        m_DeforestationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f2120
void DeforestationLevel::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x21f2140
void DeforestationLevel::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x21f2260
const char * DeforestationLevelCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from DeforestationLevels";
}

// Linux XP2 RVA 0x21f2270
const char * DeforestationLevelCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DeforestationPointsPerTurn, DeforestationType, Description, MaxDeforestationPercent, "
           "Name FROM DeforestationLevels ORDER BY rowid";
}

} // namespace GameCore::Definition
