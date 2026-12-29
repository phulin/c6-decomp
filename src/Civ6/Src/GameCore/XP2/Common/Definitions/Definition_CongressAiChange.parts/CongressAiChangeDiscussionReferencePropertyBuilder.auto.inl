#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.parts/CongressAiChangeDiscussionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CongressAiChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
namespace GameCore::Definition {
inline const char * CongressAiChangeDiscussionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Discussions as T1 "
           "inner join CongressAiChanges as T2 on T2.DiscussionType = T1.DiscussionType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void CongressAiChangeDiscussionReferencePropertyBuilder::AssignProperty(GameCore::Definition::CongressAiChange * row, const GameCore::Definition::Discussion * value) {
    row->SetDiscussionReference(value);
}
}
