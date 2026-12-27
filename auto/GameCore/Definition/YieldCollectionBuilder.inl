#pragma once
#include "GameCore/Definition/YieldCollectionBuilder.hpp"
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
