#include "GameCore/Definition/Building_YieldPerEraCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building_YieldPerEra.hpp"
#include "au/GameCore/Definition/Building_YieldPerEraCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eeae0
GameCore::Definition::Building_YieldPerEra * Building_YieldPerEraCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2228330
    auto* row = new Building_YieldPerEra();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}





} // namespace GameCore::Definition
