#include "GameCore/Definition/Improvement_MODECollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement_MODE.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200190
GameCore::Definition::Improvement_MODE * Improvement_MODECollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223c050
    auto* row = new Improvement_MODE();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsCorporation(query->GetBool(1));
    row->SetImprovementType(query->GetText(2));
    row->SetIsIndustry(query->GetBool(3));
    return row;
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
