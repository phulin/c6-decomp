#pragma once
#include "GameCore/Definition/DistrictReplacesCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
namespace GameCore::Definition {
inline const char * DistrictReplacesCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DistrictReplaces as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.CivUniqueDistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void DistrictReplacesCollectionPropertyBuilder::AssignProperty(District * district, DistrictReplaceReferenceCollection && replacesCollection) {
    district->SetReplacesCollection(std::move(replacesCollection));
}
}
