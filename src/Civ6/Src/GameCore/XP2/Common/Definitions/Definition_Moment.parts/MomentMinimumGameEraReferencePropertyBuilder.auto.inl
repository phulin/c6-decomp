#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.parts/MomentMinimumGameEraReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
namespace GameCore::Definition {
inline const char * MomentMinimumGameEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join Moments as T2 on T2.MinimumGameEra = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void MomentMinimumGameEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::Moment * row, const GameCore::Definition::Era * value) {
    row->SetMinimumGameEraReference(value);
}
}
