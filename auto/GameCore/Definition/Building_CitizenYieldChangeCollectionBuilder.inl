#pragma once
#include "GameCore/Definition/Building_CitizenYieldChangeCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * Building_CitizenYieldChangeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_CitizenYieldChanges";
}
}
namespace GameCore::Definition {
inline const char * Building_CitizenYieldChangeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, YieldChange, YieldType FROM Building_CitizenYieldChanges ORDER BY rowid";
}
}
