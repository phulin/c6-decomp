#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
namespace GameCore::Definition {
inline const char * DiscussionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Discussions";
}
}
namespace GameCore::Definition {
inline const char * DiscussionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, DiscussionType, EmergencyType, Name, ProposalType FROM Discussions ORDER "
           "BY rowid";
}
}
