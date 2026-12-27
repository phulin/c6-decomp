#include "GameCore/Definition/Feature_XP2CollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Feature_XP2.hpp"
#include "au/GameCore/Definition/Feature_XP2CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f96d0
GameCore::Definition::Feature_XP2 * Feature_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2234e30
    auto* row = new Feature_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsEruptable(query->GetBool(1));
    row->SetFeatureType(query->GetText(2));
    row->SetIsValidDistrictPlacement(query->GetBool(3));
    row->SetIsValidForReplacement(query->GetBool(4));
    row->SetIsValidWonderPlacement(query->GetBool(5));
    row->SetIsVolcano(query->GetBool(6));
    return row;
}





} // namespace GameCore::Definition
