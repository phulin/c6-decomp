#include "GameCore/Definition/BuildingConditionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BuildingCondition.hpp"
#include "au/GameCore/Definition/BuildingConditionCollectionBuilder.cpp.h"

namespace GameCore::Definition {







} // namespace GameCore::Definition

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
