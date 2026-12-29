#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_BuildChargeProduction.h"
namespace GameCore::Definition {
inline const char * District_BuildChargeProductionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from District_BuildChargeProductions";
}
}
namespace GameCore::Definition {
inline const char * District_BuildChargeProductionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictType, PercentProductionPerCharge, UnitType FROM "
           "District_BuildChargeProductions ORDER BY rowid";
}
}
