#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_ResourceCost.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/Project_ResourceCostCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206e00
GameCore::Definition::Project_ResourceCost * Project_ResourceCostCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2243590
    auto* row = new Project_ResourceCost();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetProjectType(query->GetText(1));
    row->SetResourceType(query->GetText(2));
    row->SetStartProductionCost(query->GetInt(3));
    return row;
}

} // namespace GameCore::Definition
