#include "GameCore/Definition/Building_YieldDistrictCopyCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building_YieldDistrictCopy.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee950
GameCore::Definition::Building_YieldDistrictCopy * Building_YieldDistrictCopyCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2227fa0
    auto* row = new Building_YieldDistrictCopy();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetNewYieldType(query->GetText(2));
    row->SetOldYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21eea10
const char * Building_YieldDistrictCopyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_YieldDistrictCopies";
}

// Linux XP2 RVA 0x21eea20
const char * Building_YieldDistrictCopyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, NewYieldType, OldYieldType FROM Building_YieldDistrictCopies ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
