#include "GameCore/Definition/Feature_RemoveCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Feature_Remove.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9470
GameCore::Definition::Feature_Remove * Feature_RemoveCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2234b40
    auto* row = new Feature_Remove();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFeatureType(query->GetText(1));
    row->SetYield(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21f9530
const char * Feature_RemoveCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Feature_Removes";
}

// Linux XP2 RVA 0x21f9540
const char * Feature_RemoveCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType, Yield, YieldType FROM Feature_Removes ORDER BY rowid";
}

} // namespace GameCore::Definition
