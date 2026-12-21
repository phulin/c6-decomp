#include "GameCore/Definition/BuildingConditionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BuildingCondition.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ed730
GameCore::Definition::BuildingCondition * BuildingConditionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2226870
    auto* row = new BuildingCondition();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetIsUnlocksFromEffect(query->GetBool(2));
    return row;
}

// Linux XP2 RVA 0x21ed7d0
const char * BuildingConditionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BuildingConditions";
}

// Linux XP2 RVA 0x21ed7e0
const char * BuildingConditionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, UnlocksFromEffect FROM BuildingConditions ORDER BY rowid";
}

} // namespace GameCore::Definition
