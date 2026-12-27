#include "GameCore/Definition/Project_BuildingCostCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Project_BuildingCost.hpp"
#include "au/GameCore/Definition/Project_BuildingCostCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22068c0
GameCore::Definition::Project_BuildingCost * Project_BuildingCostCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2242fe0
    auto* row = new Project_BuildingCost();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetConsumedBuildingType(query->GetText(1));
    row->SetProjectType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
