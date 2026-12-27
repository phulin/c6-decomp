#pragma once
#include "GameCore/Definition/GreatPersonClassDistrictReferencePropertyBuilder.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
namespace GameCore::Definition {
inline const char * GreatPersonClassDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join GreatPersonClasses as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void GreatPersonClassDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatPersonClass * row, const GameCore::Definition::District * value) {
    row->SetDistrictReference(value);
}
}
