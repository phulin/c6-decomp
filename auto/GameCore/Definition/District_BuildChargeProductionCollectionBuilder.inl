#pragma once
#include "GameCore/Definition/District_BuildChargeProductionCollectionBuilder.hpp"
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
