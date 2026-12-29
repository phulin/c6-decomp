#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictProjectCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
namespace GameCore::Definition {
inline const char * DistrictProjectCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.PrereqDistrict "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void DistrictProjectCollectionPropertyBuilder::AssignProperty(District * district, ProjectReferenceCollection && projectCollection) {
    district->SetProjectCollection(std::move(projectCollection));
}
}
