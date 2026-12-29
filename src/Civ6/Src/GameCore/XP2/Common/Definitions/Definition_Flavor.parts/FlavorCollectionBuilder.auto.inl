#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Flavor.h"
namespace GameCore::Definition {
inline const char * FlavorCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Flavors";
}
}
namespace GameCore::Definition {
inline const char * FlavorCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FlavorType FROM Flavors ORDER BY rowid";
}
}
