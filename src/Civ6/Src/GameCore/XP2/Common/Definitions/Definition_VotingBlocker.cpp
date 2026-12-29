#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_VotingBlocker.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231f3b0
const char * VotingBlocker::GetTypeName() const {
    return m_VotingBlockerType.c_str();
}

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

} // namespace GameCore::Definition

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f210
void VotingBlocker::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x221f230
void VotingBlocker::SetVotingBlockerType(const char * votingBlockerType) {
    if (votingBlockerType) {
        m_VotingBlockerType = votingBlockerType;
        m_VotingBlockerTypeHash = GameCore::Utilities::MakeHash(votingBlockerType);
    } else {
        m_VotingBlockerType.Empty();
        m_VotingBlockerTypeHash = 0;
    }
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
