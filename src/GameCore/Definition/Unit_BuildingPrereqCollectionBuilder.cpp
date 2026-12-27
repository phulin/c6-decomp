#include "GameCore/Definition/Unit_BuildingPrereqCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Unit_BuildingPrereq.hpp"
#include "au/GameCore/Definition/Unit_BuildingPrereqCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e3b0
GameCore::Definition::Unit_BuildingPrereq * Unit_BuildingPrereqCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2276fb0
    auto* row = new Unit_BuildingPrereq();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetNumSupported(query->GetInt(1));
    row->SetPrereqBuilding(query->GetText(2));
    row->SetUnit(query->GetText(3));
    return row;
}





} // namespace GameCore::Definition
