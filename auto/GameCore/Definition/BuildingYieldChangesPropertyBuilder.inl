#pragma once
#include "GameCore/Definition/BuildingYieldChangesPropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
namespace GameCore::Definition {
inline const char * BuildingYieldChangesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Building_YieldChanges as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void BuildingYieldChangesPropertyBuilder::AssignProperty(Building * building, Building_YieldChangeReferenceCollection && yieldChanges) {
    building->SetYieldChanges(std::move(yieldChanges));
}
}
