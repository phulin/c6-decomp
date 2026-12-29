#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP1.parts/DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP1.h"
namespace GameCore::Definition {
inline const char * DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CommemorationTypes as T1 "
           "inner join DiplomaticActions_XP1 as T2 on T2.RequiresGoldenAgeCommemorationType = T1.CommemorationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void DiplomaticAction_XP1RequiresGoldenAgeCommemorationTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::DiplomaticAction_XP1 * row, const GameCore::Definition::CommemorationType * value) {
    row->SetRequiresGoldenAgeCommemorationTypeReference(value);
}
}
