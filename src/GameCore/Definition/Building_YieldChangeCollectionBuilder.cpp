#include "GameCore/Definition/Building_YieldChangeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building_YieldChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee6b0
GameCore::Definition::Building_YieldChange * Building_YieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2227ca0
    auto* row = new Building_YieldChange();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21ee770
const char * Building_YieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_YieldChanges";
}

// Linux XP2 RVA 0x21ee780
const char * Building_YieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, YieldChange, YieldType FROM Building_YieldChanges ORDER BY rowid";
}

} // namespace GameCore::Definition
