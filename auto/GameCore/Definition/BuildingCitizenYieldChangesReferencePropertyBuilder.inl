#pragma once
#include "GameCore/Definition/BuildingCitizenYieldChangesReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
namespace GameCore::Definition {
inline const char * BuildingCitizenYieldChangesReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Building_CitizenYieldChanges as T1 "
           "inner join Buildings as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void BuildingCitizenYieldChangesReferencePropertyBuilder::AssignProperty(Building * building, Building_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference) {
    building->SetCitizenYieldChangesReference(std::move(citizenYieldChangesReference));
}
}
