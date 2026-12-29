#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_CitizenYieldChange.h"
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
