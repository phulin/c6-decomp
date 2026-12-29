#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingCondition.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/BuildingConditionCollectionBuilder.cpp.h"

namespace GameCore::Definition {

GameCore::Definition::BuildingCondition * BuildingConditionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2226870
    auto* row = new BuildingCondition();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetIsUnlocksFromEffect(query->GetBool(2));
    return row;
}

} // namespace GameCore::Definition
