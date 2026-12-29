#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.parts/CongressAiChangeResolutionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
namespace GameCore::Definition {
inline const char * CongressAiChangeResolutionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resolutions as T1 "
           "inner join CongressAiChanges as T2 on T2.ResolutionType = T1.ResolutionType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void CongressAiChangeResolutionReferencePropertyBuilder::AssignProperty(GameCore::Definition::CongressAiChange * row, const GameCore::Definition::Resolution * value) {
    row->SetResolutionReference(value);
}
}
