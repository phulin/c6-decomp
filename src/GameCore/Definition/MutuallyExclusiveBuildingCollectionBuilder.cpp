#include "GameCore/Definition/MutuallyExclusiveBuildingCollectionBuilder.hpp"
#include "Database/interfaces.hpp"
#include "GameCore/Definition/mutually_exclusive_building.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203540
MutuallyExclusiveBuilding* MutuallyExclusiveBuildingCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1* query) {
    auto row = std::make_unique<MutuallyExclusiveBuilding>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuilding(query->GetText(1));
    row->SetMutuallyExclusiveBuilding(query->GetText(2));
    return row.release();
}

// Linux XP2 RVA 0x22035e0
const char* MutuallyExclusiveBuildingCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MutuallyExclusiveBuildings";
}

// Linux XP2 RVA 0x22035f0
const char* MutuallyExclusiveBuildingCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Building, MutuallyExclusiveBuilding FROM MutuallyExclusiveBuildings ORDER BY rowid";
}

} // namespace GameCore::Definition
