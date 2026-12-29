#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyRandomCost.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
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
