#include "GameCore/Definition/MutuallyExclusiveBuildingCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuilding.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203540
GameCore::Definition::MutuallyExclusiveBuilding * MutuallyExclusiveBuildingCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223f4f0
    auto* row = new MutuallyExclusiveBuilding();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuilding(query->GetText(1));
    row->SetMutuallyExclusiveBuilding(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x22035e0
const char * MutuallyExclusiveBuildingCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MutuallyExclusiveBuildings";
}

// Linux XP2 RVA 0x22035f0
const char * MutuallyExclusiveBuildingCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Building, MutuallyExclusiveBuilding FROM MutuallyExclusiveBuildings ORDER BY rowid";
}

} // namespace GameCore::Definition
