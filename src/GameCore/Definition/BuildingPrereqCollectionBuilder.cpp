#include "GameCore/Definition/BuildingPrereqCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BuildingPrereq.hpp"
#include "au/GameCore/Definition/BuildingPrereqCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ed840
GameCore::Definition::BuildingPrereq * BuildingPrereqCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22269d0
    auto* row = new BuildingPrereq();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuilding(query->GetText(1));
    row->SetPrereqBuilding(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
