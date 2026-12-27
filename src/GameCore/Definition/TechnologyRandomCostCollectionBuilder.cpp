#include "GameCore/Definition/TechnologyRandomCostCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/TechnologyRandomCost.hpp"
#include "au/GameCore/Definition/TechnologyRandomCostCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219a00
GameCore::Definition::TechnologyRandomCost * TechnologyRandomCostCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2271d10
    auto* row = new TechnologyRandomCost();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCost(query->GetInt(1));
    row->SetTechnologyType(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
