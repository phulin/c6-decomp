#include "GameCore/Definition/UnitUpgradeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitUpgrade.hpp"
#include "au/GameCore/Definition/UnitUpgradeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e2b0
GameCore::Definition::UnitUpgrade * UnitUpgradeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2276d40
    auto* row = new UnitUpgrade();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetUnit(query->GetText(1));
    row->SetUpgradeUnit(query->GetText(2));
    return row;
}





} // namespace GameCore::Definition
