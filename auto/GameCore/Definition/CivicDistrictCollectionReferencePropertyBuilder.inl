#pragma once
#include "GameCore/Definition/CivicDistrictCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
namespace GameCore::Definition {
inline const char * CivicDistrictCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join Civics as T2 on T2.CivicType = T1.PrereqCivic "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void CivicDistrictCollectionReferencePropertyBuilder::AssignProperty(Civic * civic, DistrictReferenceCollection && districtCollectionReference) {
    civic->SetDistrictCollectionReference(std::move(districtCollectionReference));
}
}
