#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedGreatPersonClass.h"
namespace GameCore::Definition {
inline const char * ExcludedGreatPersonClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ExcludedGreatPersonClasses";
}
}
namespace GameCore::Definition {
inline const char * ExcludedGreatPersonClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatPersonClassType, TraitType FROM ExcludedGreatPersonClasses ORDER BY rowid";
}
}
