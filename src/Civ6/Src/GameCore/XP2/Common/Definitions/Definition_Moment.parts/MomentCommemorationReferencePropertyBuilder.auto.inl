#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.parts/MomentCommemorationReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
namespace GameCore::Definition {
inline const char * MomentCommemorationReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CommemorationTypes as T1 "
           "inner join Moments as T2 on T2.CommemorationType = T1.CommemorationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void MomentCommemorationReferencePropertyBuilder::AssignProperty(GameCore::Definition::Moment * row, const GameCore::Definition::CommemorationType * value) {
    row->SetCommemorationReference(value);
}
}
