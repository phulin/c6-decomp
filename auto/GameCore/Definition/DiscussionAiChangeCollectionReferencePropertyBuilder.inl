#pragma once
#include "GameCore/Definition/DiscussionAiChangeCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Discussion.hpp"
namespace GameCore::Definition {
inline const char * DiscussionAiChangeCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CongressAiChanges as T1 "
           "inner join Discussions as T2 on T2.DiscussionType = T1.DiscussionType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void DiscussionAiChangeCollectionReferencePropertyBuilder::AssignProperty(Discussion * discussion, CongressAiChangeReferenceCollection && aiChangeCollectionReference) {
    discussion->SetAiChangeCollectionReference(std::move(aiChangeCollectionReference));
}
}
