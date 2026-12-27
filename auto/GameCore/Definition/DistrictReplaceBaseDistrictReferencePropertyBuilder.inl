#pragma once
#include "GameCore/Definition/DistrictReplaceBaseDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
namespace GameCore::Definition {
inline const char * DistrictReplaceBaseDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join DistrictReplaces as T2 on T2.ReplacesDistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void DistrictReplaceBaseDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::DistrictReplace * row, const GameCore::Definition::District * value) {
    row->SetBaseDistrictReference(value);
}
}
