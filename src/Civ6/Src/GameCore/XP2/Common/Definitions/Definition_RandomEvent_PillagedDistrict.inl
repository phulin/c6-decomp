#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_PillagedDistrict.h"
namespace GameCore::Definition {
inline const char * RandomEvent_PillagedDistrictCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_PillagedDistricts";
}
}
namespace GameCore::Definition {
inline const char * RandomEvent_PillagedDistrictCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictType, RandomEventType FROM RandomEvent_PillagedDistricts ORDER BY rowid";
}
}
