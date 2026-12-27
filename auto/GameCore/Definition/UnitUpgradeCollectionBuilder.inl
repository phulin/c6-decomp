#pragma once
#include "GameCore/Definition/UnitUpgradeCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * UnitUpgradeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitUpgrades";
}
}
namespace GameCore::Definition {
inline const char * UnitUpgradeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Unit, UpgradeUnit FROM UnitUpgrades ORDER BY rowid";
}
}
