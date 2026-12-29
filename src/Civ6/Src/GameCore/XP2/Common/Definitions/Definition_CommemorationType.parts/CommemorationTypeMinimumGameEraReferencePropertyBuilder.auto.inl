#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationTypeMinimumGameEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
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
