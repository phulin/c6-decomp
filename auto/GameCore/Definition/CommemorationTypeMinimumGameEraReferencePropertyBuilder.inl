#pragma once
#include "GameCore/Definition/CommemorationTypeMinimumGameEraReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/Era.hpp"
namespace GameCore::Definition {
inline const char * CommemorationTypeMinimumGameEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join CommemorationTypes as T2 on T2.MinimumGameEra = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void CommemorationTypeMinimumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::CommemorationType * row, const GameCore::Definition::Era * value) {
    row->SetMinimumGameEraReference(value);
}
}
