#pragma once
#include "GameCore/Definition/Building_YieldChangeBonusWithPowerCollectionBuilder.hpp"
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
