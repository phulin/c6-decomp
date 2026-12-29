#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChangeBonusWithPower.h"
namespace GameCore::Definition {
inline const char * Building_YieldChangeBonusWithPowerCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_YieldChangesBonusWithPower";
}
}
namespace GameCore::Definition {
inline const char * Building_YieldChangeBonusWithPowerCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, YieldChange, YieldType FROM Building_YieldChangesBonusWithPower ORDER BY"
           " rowid";
}
}
