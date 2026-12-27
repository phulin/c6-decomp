#pragma once
#include "GameCore/Definition/BuildingYieldDistrictCopyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
namespace GameCore::Definition {
inline const char * BuildingYieldDistrictCopyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Building_YieldDistrictCopies as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void BuildingYieldDistrictCopyReferencePropertyBuilder::AssignProperty(Building * building, Building_YieldDistrictCopyReferenceCollection && yieldDistrictCopyReference) {
    building->SetYieldDistrictCopyReference(std::move(yieldDistrictCopyReference));
}
}
