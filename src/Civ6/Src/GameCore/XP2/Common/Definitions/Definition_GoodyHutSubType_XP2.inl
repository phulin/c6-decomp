#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType_XP2.h"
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
