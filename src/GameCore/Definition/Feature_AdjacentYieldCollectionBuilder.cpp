#include "GameCore/Definition/Feature_AdjacentYieldCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Feature_AdjacentYield.hpp"
#include "au/GameCore/Definition/Feature_AdjacentYieldCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9260
GameCore::Definition::Feature_AdjacentYield * Feature_AdjacentYieldCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2234970
    auto* row = new Feature_AdjacentYield();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFeatureType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}





} // namespace GameCore::Definition
