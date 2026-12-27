#pragma once
#include "GameCore/Definition/BuildingAdjacentDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
namespace GameCore::Definition {
inline const char * BuildingAdjacentDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join Buildings as T2 on T2.AdjacentDistrict = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void BuildingAdjacentDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building * row, const GameCore::Definition::District * value) {
    row->SetAdjacentDistrictReference(value);
}
}
