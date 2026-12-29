#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.parts/Improvement_MODE.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_MODE.parts/Improvement_MODE.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231cae0
const char * Improvement_MODE::GetTypeName() const {
    return m_ImprovementType.c_str();
}

GameCore::Definition::Improvement_MODE * Improvement_MODECollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223c050
    auto* row = new Improvement_MODE();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsCorporation(query->GetBool(1));
    row->SetImprovementType(query->GetText(2));
    row->SetIsIndustry(query->GetBool(3));
    return row;
}

// Linux XP2 RVA 0x2200150
void Improvement_MODE::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
        m_ImprovementTypeHash = GameCore::Utilities::MakeHash(improvementType);
    } else {
        m_ImprovementType.Empty();
        m_ImprovementTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2200250
const char * Improvement_MODECollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvements_MODE";
}

// Linux XP2 RVA 0x2200260
const char * Improvement_MODECollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Corporation, ImprovementType, Industry FROM Improvements_MODE ORDER BY rowid";
}

} // namespace GameCore::Definition
