#include "GameCore/Definition/Adjacent_AppealYieldChangeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Adjacent_AppealYieldChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e7df0
GameCore::Definition::Adjacent_AppealYieldChange * Adjacent_AppealYieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22205b0
    auto* row = new Adjacent_AppealYieldChange();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetDescription(query->GetText(2));
    row->SetDistrictType(query->GetText(3));
    row->SetMaximumValue(query->GetInt(4));
    row->SetMinimumValue(query->GetInt(5));
    row->SetIsUnimproved(query->GetBool(6));
    row->SetYieldChange(query->GetInt(7));
    row->SetYieldType(query->GetText(8));
    return row;
}

// Linux XP2 RVA 0x21e7f50
const char * Adjacent_AppealYieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Adjacent_AppealYieldChanges";
}

// Linux XP2 RVA 0x21e7f60
const char * Adjacent_AppealYieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, Description, DistrictType, MaximumValue, MinimumValue, Unimproved, "
           "YieldChange, YieldType FROM Adjacent_AppealYieldChanges ORDER BY rowid";
}

} // namespace GameCore::Definition
