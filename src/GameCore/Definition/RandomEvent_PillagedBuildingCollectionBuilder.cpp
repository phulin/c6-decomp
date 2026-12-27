#include "GameCore/Definition/RandomEvent_PillagedBuildingCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/RandomEvent_PillagedBuilding.hpp"
#include "au/GameCore/Definition/RandomEvent_PillagedBuildingCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209840
GameCore::Definition::RandomEvent_PillagedBuilding * RandomEvent_PillagedBuildingCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2245fd0
    auto* row = new RandomEvent_PillagedBuilding();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetRandomEventType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
