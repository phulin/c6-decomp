#pragma once
#include "GameCore/Definition/CongressAiChangeDiscussionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/CongressAiChange.hpp"
#include "GameCore/Definition/Discussion.hpp"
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
