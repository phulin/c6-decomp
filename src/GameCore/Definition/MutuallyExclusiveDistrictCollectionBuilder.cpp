#include "GameCore/Definition/MutuallyExclusiveDistrictCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrict.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203660
GameCore::Definition::MutuallyExclusiveDistrict * MutuallyExclusiveDistrictCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223f760
    auto* row = new MutuallyExclusiveDistrict();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDistrict(query->GetText(1));
    row->SetMutuallyExclusiveDistrict(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2203700
const char * MutuallyExclusiveDistrictCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MutuallyExclusiveDistricts";
}

// Linux XP2 RVA 0x2203710
const char * MutuallyExclusiveDistrictCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, District, MutuallyExclusiveDistrict FROM MutuallyExclusiveDistricts ORDER BY rowid";
}

} // namespace GameCore::Definition
