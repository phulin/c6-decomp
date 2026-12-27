#pragma once
#include "GameCore/Definition/BarbarianTribe_UnitConditionCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * BarbarianTribe_UnitConditionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribe_UnitConditions";
}
}
namespace GameCore::Definition {
inline const char * BarbarianTribe_UnitConditionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, MaxPerTribe, ReplacesUnitType, TribeType, UnitType FROM BarbarianTribe_UnitConditions "
           "ORDER BY rowid";
}
}
