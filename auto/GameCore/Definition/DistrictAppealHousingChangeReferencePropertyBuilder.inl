#pragma once
#include "GameCore/Definition/DistrictAppealHousingChangeReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
namespace GameCore::Definition {
inline const char * DistrictAppealHousingChangeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from AppealHousingChanges as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void DistrictAppealHousingChangeReferencePropertyBuilder::AssignProperty(District * district, AppealHousingChangeReferenceCollection && appealHousingChangeReference) {
    district->SetAppealHousingChangeReference(std::move(appealHousingChangeReference));
}
}
