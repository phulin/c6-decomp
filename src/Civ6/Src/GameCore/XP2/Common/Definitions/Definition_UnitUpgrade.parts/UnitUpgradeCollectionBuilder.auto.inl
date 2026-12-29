#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitUpgrade.h"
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
