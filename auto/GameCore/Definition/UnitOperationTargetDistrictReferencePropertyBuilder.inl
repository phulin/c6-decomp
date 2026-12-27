#pragma once
#include "GameCore/Definition/UnitOperationTargetDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
namespace GameCore::Definition {
inline const char * UnitOperationTargetDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join UnitOperations as T2 on T2.TargetDistrict = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void UnitOperationTargetDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitOperation * row, const GameCore::Definition::District * value) {
    row->SetTargetDistrictReference(value);
}
}
