#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
namespace GameCore::Definition {
inline const char * YieldCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Yields";
}
}
namespace GameCore::Definition {
inline const char * YieldCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DefaultValue, IconString, Name, OccupiedCityChange, YieldType FROM Yields ORDER BY "
           "rowid";
}
}
