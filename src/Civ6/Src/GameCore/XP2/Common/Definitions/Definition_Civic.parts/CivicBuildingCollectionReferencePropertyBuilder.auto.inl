#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicBuildingCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
namespace GameCore::Definition {
inline const char * CivicBuildingCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Civics as T2 on T2.CivicType = T1.PrereqCivic "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void CivicBuildingCollectionReferencePropertyBuilder::AssignProperty(Civic * civic, BuildingReferenceCollection && buildingCollectionReference) {
    civic->SetBuildingCollectionReference(std::move(buildingCollectionReference));
}
}
