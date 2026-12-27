#pragma once
#include "GameCore/Definition/Building_BuildChargeProductionCollectionBuilder.hpp"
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
