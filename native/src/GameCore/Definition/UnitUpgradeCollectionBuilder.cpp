#include "GameCore/Definition/UnitUpgradeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitUpgrade.hpp"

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

// Linux XP2 RVA 0x221e350
const char * UnitUpgradeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitUpgrades";
}

// Linux XP2 RVA 0x221e360
const char * UnitUpgradeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Unit, UpgradeUnit FROM UnitUpgrades ORDER BY rowid";
}

} // namespace GameCore::Definition
