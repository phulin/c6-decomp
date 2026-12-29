#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_VotingBlocker.h"
namespace GameCore::Definition {
inline const char * VotingBlockerCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from VotingBlockers";
}
}
namespace GameCore::Definition {
inline const char * VotingBlockerCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, NoDownvote, NoUpvote, VotingBlockerType FROM VotingBlockers ORDER BY "
           "rowid";
}
}
