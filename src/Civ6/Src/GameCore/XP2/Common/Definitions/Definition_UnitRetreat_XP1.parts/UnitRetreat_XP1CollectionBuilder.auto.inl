#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitRetreat_XP1.h"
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
