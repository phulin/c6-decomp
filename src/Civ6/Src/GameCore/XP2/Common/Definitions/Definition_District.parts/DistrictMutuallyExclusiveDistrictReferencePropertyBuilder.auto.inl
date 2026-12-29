#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictMutuallyExclusiveDistrictReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
namespace GameCore::Definition {
inline const char * DistrictMutuallyExclusiveDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from MutuallyExclusiveDistricts as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.District "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void DistrictMutuallyExclusiveDistrictReferencePropertyBuilder::AssignProperty(District * district, MutuallyExclusiveDistrictReferenceCollection && mutuallyExclusiveDistrictReference) {
    district->SetMutuallyExclusiveDistrictReference(std::move(mutuallyExclusiveDistrictReference));
}
}
