#include "GameCore/Definition/Feature_FloodplainCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Feature_Floodplain.hpp"
#include "au/GameCore/Definition/Feature_FloodplainCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9390
GameCore::Definition::Feature_Floodplain * Feature_FloodplainCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2234af0
    auto* row = new Feature_Floodplain();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFeatureType(query->GetText(1));
    return row;
}





} // namespace GameCore::Definition
