#pragma once
#include "GameCore/Definition/DistrictReplacedByCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
namespace GameCore::Definition {
inline const char * DistrictReplacedByCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DistrictReplaces as T1 "
           "inner join Districts as T2 on T2.DistrictType = T1.ReplacesDistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void DistrictReplacedByCollectionPropertyBuilder::AssignProperty(District * district, DistrictReplaceReferenceCollection && replacedByCollection) {
    district->SetReplacedByCollection(std::move(replacedByCollection));
}
}
