#pragma once
#include "GameCore/Definition/DistrictGreatPersonPointsReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
namespace GameCore::Definition {
inline const char * DistrictGreatPersonPointsReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from District_GreatPersonPoints as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void DistrictGreatPersonPointsReferencePropertyBuilder::AssignProperty(District * district, District_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    district->SetGreatPersonPointsReference(std::move(greatPersonPointsReference));
}
}
