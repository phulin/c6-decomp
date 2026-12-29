#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldsOutsideTerritory.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldsOutsideTerritory.parts/Improvement_YieldsOutsideTerritory.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231cc50
const char * Improvement_YieldsOutsideTerritory::GetTypeName() const {
    return m_ImprovementType.c_str();
}

// Linux XP2 RVA 0x2201190
void Improvement_YieldsOutsideTerritory::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
        m_ImprovementTypeHash = GameCore::Utilities::MakeHash(improvementType);
    } else {
        m_ImprovementType.Empty();
        m_ImprovementTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22011d0
GameCore::Definition::Improvement_YieldsOutsideTerritory * Improvement_YieldsOutsideTerritoryCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223d8b0
    auto* row = new Improvement_YieldsOutsideTerritory();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    return row;
}

// Linux XP2 RVA 0x2201250
const char * Improvement_YieldsOutsideTerritoryCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_YieldsOutsideTerritories";
}

// Linux XP2 RVA 0x2201260
const char * Improvement_YieldsOutsideTerritoryCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType FROM Improvement_YieldsOutsideTerritories ORDER BY rowid";
}

} // namespace GameCore::Definition
