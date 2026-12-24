#include "GameCore/Definition/Project_YieldConversionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Project_YieldConversion.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207440
GameCore::Definition::Project_YieldConversion * Project_YieldConversionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2243df0
    auto* row = new Project_YieldConversion();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetPercentOfProductionRate(query->GetInt(1));
    row->SetProjectType(query->GetText(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x2207500
const char * Project_YieldConversionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Project_YieldConversions";
}

// Linux XP2 RVA 0x2207510
const char * Project_YieldConversionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, PercentOfProductionRate, ProjectType, YieldType FROM Project_YieldConversions ORDER BY"
           " rowid";
}

} // namespace GameCore::Definition
