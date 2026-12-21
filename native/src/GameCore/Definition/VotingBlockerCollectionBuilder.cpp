#include "GameCore/Definition/VotingBlockerCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/VotingBlocker.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f270
GameCore::Definition::VotingBlocker * VotingBlockerCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2277840
    auto* row = new VotingBlocker();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->GetText(1));
    row->SetIsNoDownvote(query->GetBool(2));
    row->SetIsNoUpvote(query->GetBool(3));
    row->SetVotingBlockerType(query->GetText(4));
    return row;
}

// Linux XP2 RVA 0x221f350
const char * VotingBlockerCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from VotingBlockers";
}

// Linux XP2 RVA 0x221f360
const char * VotingBlockerCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, NoDownvote, NoUpvote, VotingBlockerType FROM VotingBlockers ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
