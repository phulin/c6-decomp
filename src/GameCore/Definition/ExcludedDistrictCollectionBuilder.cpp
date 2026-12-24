#include "GameCore/Definition/ExcludedDistrictCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/ExcludedDistrict.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8440
GameCore::Definition::ExcludedDistrict * ExcludedDistrictCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2233120
    auto* row = new ExcludedDistrict();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDistrictType(query->GetText(1));
    row->SetTraitType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21f84e0
const char * ExcludedDistrictCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ExcludedDistricts";
}

// Linux XP2 RVA 0x21f84f0
const char * ExcludedDistrictCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictType, TraitType FROM ExcludedDistricts ORDER BY rowid";
}

} // namespace GameCore::Definition
