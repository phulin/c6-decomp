#include "GameCore/Definition/CivicRandomCostCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/CivicRandomCost.hpp"
#include "au/GameCore/Definition/CivicRandomCostCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ef740
GameCore::Definition::CivicRandomCost * CivicRandomCostCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2229780
    auto* row = new CivicRandomCost();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivicType(query->GetText(1));
    row->SetCost(query->GetInt(2));
    return row;
}





} // namespace GameCore::Definition
