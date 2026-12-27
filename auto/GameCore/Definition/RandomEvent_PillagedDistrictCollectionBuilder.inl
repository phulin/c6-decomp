#pragma once
#include "GameCore/Definition/RandomEvent_PillagedDistrictCollectionBuilder.hpp"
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
