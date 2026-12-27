#pragma once
#include "GameCore/Definition/UnitRetreat_XP1CollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * UnitRetreat_XP1CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitRetreats_XP1";
}
}
namespace GameCore::Definition {
inline const char * UnitRetreat_XP1CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, ImprovementType, UnitRetreatType, UnitType FROM UnitRetreats_XP1 ORDER "
           "BY rowid";
}
}
