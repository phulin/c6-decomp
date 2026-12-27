#include "GameCore/Definition/ExcludedDistrictCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/ExcludedDistrict.hpp"
#include "au/GameCore/Definition/ExcludedDistrictCollectionBuilder.cpp.h"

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





} // namespace GameCore::Definition
