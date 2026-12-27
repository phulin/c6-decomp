#pragma once
#include "GameCore/Definition/RandomEvent_DamagedUnitCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * RandomEvent_DamagedUnitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_DamagedUnits";
}
}
namespace GameCore::Definition {
inline const char * RandomEvent_DamagedUnitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, RandomEventType, UnitType FROM RandomEvent_DamagedUnits ORDER BY rowid";
}
}
