#pragma once
#include "GameCore/Definition/GoodyHutSubType_XP2CollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * GoodyHutSubType_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GoodyHutSubTypes_XP2";
}
}
namespace GameCore::Definition {
inline const char * GoodyHutSubType_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CityState, StrategicResources, SubTypeGoodyHut FROM GoodyHutSubTypes_XP2 ORDER BY "
           "rowid";
}
}
