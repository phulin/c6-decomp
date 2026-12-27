#include "GameCore/Definition/Feature_UnitMovementCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Feature_UnitMovement.hpp"
#include "au/GameCore/Definition/Feature_UnitMovementCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f95b0
GameCore::Definition::Feature_UnitMovement * Feature_UnitMovementCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2234dc0
    auto* row = new Feature_UnitMovement();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAllowDestination(query->GetBool(1));
    row->SetIsAllowPassthrough(query->GetBool(2));
    row->SetFeatureType(query->GetText(3));
    return row;
}





} // namespace GameCore::Definition
