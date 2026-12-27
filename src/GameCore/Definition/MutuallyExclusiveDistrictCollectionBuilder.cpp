#include "GameCore/Definition/MutuallyExclusiveDistrictCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrict.hpp"
#include "au/GameCore/Definition/MutuallyExclusiveDistrictCollectionBuilder.cpp.h"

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





} // namespace GameCore::Definition
