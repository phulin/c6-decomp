#pragma once
#include "GameCore/Definition/DistrictBuildingCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
namespace GameCore::Definition {
inline const char * DistrictBuildingCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.PrereqDistrict "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void DistrictBuildingCollectionReferencePropertyBuilder::AssignProperty(District * district, BuildingReferenceCollection && buildingCollectionReference) {
    district->SetBuildingCollectionReference(std::move(buildingCollectionReference));
}
}
