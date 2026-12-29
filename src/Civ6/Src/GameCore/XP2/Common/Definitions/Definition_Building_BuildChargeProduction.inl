#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_BuildChargeProduction.h"
namespace GameCore::Definition {
inline const char * Building_BuildChargeProductionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_BuildChargeProductions";
}
}
namespace GameCore::Definition {
inline const char * Building_BuildChargeProductionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, PercentProductionPerCharge, UnitType FROM "
           "Building_BuildChargeProductions ORDER BY rowid";
}
}
