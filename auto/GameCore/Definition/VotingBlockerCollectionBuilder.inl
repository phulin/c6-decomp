#pragma once
#include "GameCore/Definition/VotingBlockerCollectionBuilder.hpp"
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
