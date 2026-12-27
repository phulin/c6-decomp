#pragma once
#include "GameCore/Definition/ExcludedGreatPersonClassCollectionBuilder.hpp"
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
