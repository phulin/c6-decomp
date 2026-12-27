#pragma once
#include "GameCore/Definition/DistrictCitizenGreatPersonPointsReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
namespace GameCore::Definition {
inline const char * DistrictCitizenGreatPersonPointsReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from District_CitizenGreatPersonPoints as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void DistrictCitizenGreatPersonPointsReferencePropertyBuilder::AssignProperty(District * district, District_CitizenGreatPersonPointReferenceCollection && citizenGreatPersonPointsReference) {
    district->SetCitizenGreatPersonPointsReference(std::move(citizenGreatPersonPointsReference));
}
}
