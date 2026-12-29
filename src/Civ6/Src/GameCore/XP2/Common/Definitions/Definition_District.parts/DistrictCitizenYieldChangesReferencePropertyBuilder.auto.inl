#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCitizenYieldChangesReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
namespace GameCore::Definition {
inline const char * DistrictCitizenYieldChangesReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from District_CitizenYieldChanges as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void DistrictCitizenYieldChangesReferencePropertyBuilder::AssignProperty(District * district, District_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference) {
    district->SetCitizenYieldChangesReference(std::move(citizenYieldChangesReference));
}
}
