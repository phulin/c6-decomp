#include "GameCore/Definition/Feature_UnitMovementCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Feature_UnitMovement.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f95b0
GameCore::Definition::Feature_UnitMovement * Feature_UnitMovementCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2234dc0
    auto* row = new Feature_UnitMovement();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAllowDestination(query->GetBool(1));
    row->SetIsAllowPassthrough(query->GetBool(2));
    row->SetFeatureType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21f9670
const char * Feature_UnitMovementCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Feature_UnitMovements";
}

// Linux XP2 RVA 0x21f9680
const char * Feature_UnitMovementCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllowDestination, AllowPassthrough, FeatureType FROM Feature_UnitMovements ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
