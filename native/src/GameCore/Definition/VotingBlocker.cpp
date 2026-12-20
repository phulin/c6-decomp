#include "String/BasicT.inl"
#include "GameCore/Definition/VotingBlocker.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2038ed0
bool GameCore::Definition::VotingBlocker::IsNoDownvote() const {
    return m_NoDownvote;
}

// Linux XP2 RVA 0x2038ee0
bool GameCore::Definition::VotingBlocker::IsNoUpvote() const {
    return m_NoUpvote;
}

// Linux XP2 RVA 0x2051360
uint32 GameCore::Definition::VotingBlocker::GetTypeHash() const {
    return m_VotingBlockerTypeHash;
}

// Linux XP2 RVA 0x22778a0
void GameCore::Definition::VotingBlocker::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22778b0
void GameCore::Definition::VotingBlocker::SetIsNoDownvote(bool noDownvote) {
    this->m_NoDownvote = noDownvote;
}

// Linux XP2 RVA 0x22778c0
void GameCore::Definition::VotingBlocker::SetIsNoUpvote(bool noUpvote) {
    this->m_NoUpvote = noUpvote;
}

// Linux XP2 RVA 0x2318910
void GameCore::Definition::VotingBlocker::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f210
void VotingBlocker::SetDescription(const char * description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x221f230
void VotingBlocker::SetVotingBlockerType(const char * votingBlockerType) {
    m_VotingBlockerType = votingBlockerType ? votingBlockerType : "";
    m_VotingBlockerTypeHash = votingBlockerType ? GameCore::Utilities::MakeHash(votingBlockerType) : 0;
}

// Linux XP2 RVA 0x231f380
void VotingBlocker::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231f3b0
const char * VotingBlocker::GetTypeName() const {
    return m_VotingBlockerType.c_str();
}

// Linux XP2 RVA 0x2277840
VotingBlocker::VotingBlocker() = default;

// Linux XP2 RVA 0x2281d50
// Linux XP2 RVA 0x2281d80
VotingBlocker::~VotingBlocker() = default;

} // namespace GameCore::Definition
