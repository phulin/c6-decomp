#include "GameCore/Definition/BuildingReplaceCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BuildingReplace.hpp"
#include "au/GameCore/Definition/BuildingReplaceCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ed980
GameCore::Definition::BuildingReplace * BuildingReplaceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2226c40
    auto* row = new BuildingReplace();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivUniqueBuildingType(query->GetText(1));
    row->SetReplacesBuildingType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
