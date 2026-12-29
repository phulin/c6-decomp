#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType.h"
namespace GameCore::Definition {
inline const char * GoodyHutSubTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GoodyHutSubTypes";
}
}
namespace GameCore::Definition {
inline const char * GoodyHutSubTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, Experience, GoodyHut, Heal, MinOneCity, ModifierID, Relic, RequiresUnit, "
           "SubTypeGoodyHut, Trader, Turn, UpgradeUnit, Weight FROM GoodyHutSubTypes ORDER BY rowid";
}
}
